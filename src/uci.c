#include "board.h"
#include "engine-struct.h"
#include "helpers.h"
#include "log.h"
#include "move.h"
#include "uci.h"
#include "wrappers.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void option_function(char *name, char *type)
{
        fprintf(stdout, "option name %s type %s\n", name, type);
}

#define SEND(MESSAGE) do { fprintf(stdout, MESSAGE "\n"); } while (0)

void uci_function(p_engine engine) {
        LOG("uci_funciton");

        (void)engine;

        SEND("id name Pike 3.0\nid author Tinius Treider");
        option_function("Hash", "spin default 16 min 1 max 4096");
        option_function("Clear Hash", "button");
        option_function("Move Overhead", "spin default 10 min 0 max 10000");
        SEND("uciok");
}

void debug_function(p_engine engine) {
        LOG("debug_function (unsupported)");

        (void)engine;
}

void isready_function(p_engine engine) {
        LOG("isready_function");

        (void)engine;

        SEND("readyok");
}

#define DELIM " \r\n"

#define ADVANCE_TOKEN() do { \
        token = p_strtok_r(NULL, DELIM, &engine->parsing_ptr); \
        if (token == NULL) { \
                LOG("setoption_function received truncated input"); \
                return; \
        } \
} while (0)

void setoption_function(p_engine engine) {
        LOG("setoption_function");

        char *token = p_strtok_r(NULL, DELIM, &engine->parsing_ptr);
        if (token == NULL) {
                LOG("setoption_function received truncated input");
                return;
        }

        if (strcmp(token, "name") != 0) {
                LOG("setoption_function received unknown token");
                return;
        }

        ADVANCE_TOKEN();

        if (strcmp(token, "Hash") == 0) {
                ADVANCE_TOKEN();
                if (strcmp(token, "value") != 0) {
                        LOG("setoption_function received unrecognized input");
                        return;
                }

                ADVANCE_TOKEN();
                char *endptr;
                const size_t hash = strtoull(token, &endptr, 0);
                if (endptr == token || hash < HASH_MIN || hash > HASH_MAX) {
                        LOG("setoption_function received unrecognized value for option Hash");
                }

                engine->options.Hash = hash;
        } else if (strcmp(token, "Clear") == 0) {
                ADVANCE_TOKEN();
                if (strcmp(token, "Hash") != 0) {
                        LOG("setoption_function received unrecognized input");
                        return;
                }

                // TODO: clear hash
        } else if (strcmp(token, "Move") == 0) {
                ADVANCE_TOKEN();
                if (strcmp(token, "Overhead") != 0) {
                        LOG("setoption_function received unrecognized input");
                        return;
                }

                ADVANCE_TOKEN();
                if (strcmp(token, "value") != 0) {
                        LOG("setoption_function received unrecognized input");
                        return;
                }

                ADVANCE_TOKEN();
                char *endptr;
                const size_t move_overhead = strtoull(token, &endptr, 0);
                if (endptr == token || move_overhead > MOVE_OVERHEAD_MAX) {
                        LOG("setoption_function received unrecognized value for option Move Overhead");
                        return;
                }

                engine->options.Move_Overhead = move_overhead;
        } else {
                LOG("setoption_function received unrecognized input");
        }
}

#undef ADVANCE_TOKEN

void register_function(p_engine engine) {
        LOG("register_function (unsupported)");

        (void)engine;
}

void ucinewgame_function(p_engine engine) {
        LOG("ucinewgame_function (stub)");

        (void)engine;

        // TODO: clear TT
}

void position_function(p_engine engine) {
        LOG("position_function");

        char *token = p_strtok_r(NULL, DELIM, &engine->parsing_ptr);
        if (token == NULL) {
                LOG("position_function received truncated input");
                return;
        }

        lock_mutex(&engine->lock);

        if (strcmp(token, "startpos") == 0) {
                set_board(engine->board, STARTPOS_FEN);
        } else if (strcmp(token, "kiwipete") == 0) {
                set_board(engine->board, KIWIPETE_FEN);
        } else if (strcmp(token, "fen") == 0) {
                char fen[256] = "";
                for (int i = 0; i < 6; i++)
                {
                        token = p_strtok_r(NULL, DELIM, &engine->parsing_ptr);
                        if (token == NULL) {
                                LOG("position_function received truncated fen");
                                unlock_mutex(&engine->lock);
                                return;
                        }
                        if (strcmp(token, "moves") == 0) {
                                LOG("position_function received truncated fen");
                                unlock_mutex(&engine->lock);
                                return;
                        }

                        strcat(fen, token);
                        if (i != 5) {
                                strcat(fen, " ");
                        }
                }

                set_board(engine->board, fen);
        } else {
                LOG("position_function received unrecognized input");
                unlock_mutex(&engine->lock);
                return;
        }

        token = p_strtok_r(NULL, DELIM, &engine->parsing_ptr);
        if (token == NULL) {
                unlock_mutex(&engine->lock);
                return;
        }
        if (strcmp(token, "moves") != 0) {
                LOG("position_function received unrecognized input");
                unlock_mutex(&engine->lock);
                return;
        }

        while ((token = p_strtok_r(NULL, DELIM, &engine->parsing_ptr)) != NULL)
        {
                const p_move move = parse_move(engine->board, token);
                if (!is_move_legal(engine->board, move)) {
                        LOG("position_function received illegal move");
                        unlock_mutex(&engine->lock);
                        return;
                }

                (void)make_move(engine->board, move);
        }

        unlock_mutex(&engine->lock);
}

void go_function(p_engine engine) { // TODO
        LOG("go_function (stub)");

        const char *token = p_strtok_r(NULL, DELIM, &engine->parsing_ptr);
        (void)token;

        post_semaphore(&engine->task);
}

void stop_function(p_engine engine) { // TODO
        LOG("stop_function (stub)");

        (void)engine;
}

void ponderhit_function(p_engine engine) { // TODO
        LOG("ponderhit_function (stub)");

        (void)engine;
}

void quit_function(p_engine engine) {
        LOG("quit_function");

        stop_function(engine);

        engine->info.kill = true;
        post_semaphore(&engine->task);
}

void d_function(p_engine engine) {
        lock_mutex(&engine->lock);

        draw_board(engine->board);

        unlock_mutex(&engine->lock);
}

#define COMMANDS X(uci) X(debug) X(isready) X(setoption) X(register) X(ucinewgame) X(position) X(go) X(stop) X(ponderhit) X(quit) X(d)

static const struct { char *string; void (*function)(p_engine engine); } functions[] = {

#define X(COMMAND) { #COMMAND, COMMAND##_function },

        COMMANDS

#undef X

};

#define UCI_BUFFER_SIZE 16483

void uci(p_engine engine)
{
        LOG("uci");

        char string[UCI_BUFFER_SIZE] = "";

        while (!engine->info.kill)
        {
                if (fgets(string, UCI_BUFFER_SIZE, stdin) == NULL) {
                        LOG("uci reached EOF");
                        return;
                }
                LOG("uci recieved command");

                char *token = p_strtok_r(string, " \r\n", &engine->parsing_ptr);
                for (size_t i = 0; i < ELEMENTS_OF(functions); i++)
                {
                        if (strcmp(token, functions[i].string) == 0) {
                                LOG("uci found token match");
                                functions[i].function(engine);
                                goto uci_command_end;
                        }
                }
                LOG("uci did not find token match");

uci_command_end:

        }
}

