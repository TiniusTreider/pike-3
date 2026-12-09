#include "board.h"
#include "engine-struct.h"
#include "helpers.h"
#include "log.h"
#include "move.h"
#include "uci.h"
#include "wrappers.h"
#include "perft.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SEND(MESSAGE) do { fprintf(stdout, MESSAGE "\n"); fflush(stdout); } while (0)

void uci_function(p_engine engine) {
        LOG("uci_funciton");

        (void)engine;

        SEND("id name Pike 3.0\nid author Tinius Treider");
        fprintf(stdout, "option name Hash type spin default %d min %d max %d\n", HASH_DEFAULT, HASH_MIN, HASH_MAX);
        fprintf(stdout, "option name Clear Hash type button\n");
        fprintf(stdout, "option name Move Overhead type spin default %d min %d max %d\n", MOVE_OVERHEAD_DEFAULT, MOVE_OVERHEAD_MIN, MOVE_OVERHEAD_MAX);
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

#define DELIM " \t\r\n"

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
                        return;
                }

                engine->options.Hash = hash;
        } else if (strcmp(token, "Clear") == 0) {
                ADVANCE_TOKEN();
                if (strcmp(token, "Hash") != 0) {
                        LOG("setoption_function received unrecognized input");
                        return;
                }

                // TODO: clear TT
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

#define GO_SPIN_COMMANDS X(wtime) X(btime) X(winc) X(binc) X(depth) X(nodes) X(movetime) // movestogo is ignored and mate is interpreted as depth, ponder and infinite are bools

#define X(COMMAND) void go_##COMMAND##_function(p_engine engine) \
{ \
        LOG("go_" #COMMAND); \
        const char *token = p_strtok_r(NULL, DELIM, &engine->parsing_ptr); \
        if (token == NULL) { \
                LOG("go_" #COMMAND " did not receive an argument"); \
                return; \
        } \
        char *endptr; \
        engine->info.COMMAND = strtoull(token, &endptr, 0); \
        if (endptr == token) { \
                LOG("go_" #COMMAND " received unrecognized argument"); \
        } \
}

        GO_SPIN_COMMANDS

#undef X

void go_movestogo_function(p_engine engine)
{
        LOG("go_movestogo_function (unsupported)");

        (void)engine;
}

void go_ponder_function(p_engine engine)
{
        LOG("go_ponder_function");

        engine->info.ponder = true;
}

void go_infinite_function(p_engine engine)
{
        LOG("go_infinite_function");

        engine->info.infinite = true;
}

void go_perft_function(p_engine engine)
{
        LOG("go_perft_function");

        const char *token = p_strtok_r(NULL, DELIM, &engine->parsing_ptr);
        if (token == NULL) {
                LOG("go_perft_function did not receive an argument");
                return;
        }

        char *endptr;
        const size_t depth = strtoull(token, &endptr, 0);
        if (endptr == token) {
                LOG("go_perft_function received unrecognized argument");
                return;
        }

        perft(engine, depth);
}

static const struct { char *string; void (*function)(p_engine engine); } go_functions[] = {

#define X(COMMAND) { #COMMAND, go_##COMMAND##_function },

        GO_SPIN_COMMANDS

#undef X

        { "mate", go_depth_function },
        { "movestogo", go_movestogo_function },
        { "ponder", go_ponder_function },
        { "infinite", go_infinite_function },
};

void go_function(p_engine engine) {
        LOG("go_function");

        lock_mutex(&engine->lock);

        engine->info.ponder = false;
        engine->info.infinite = false;

#define X(COMMAND) engine->info.COMMAND = 0;

        GO_SPIN_COMMANDS

#undef X

        const char *token = p_strtok_r(NULL, DELIM, &engine->parsing_ptr);
        if (token == NULL) {
                LOG("go_function received truncated data; interpreting as \"go infinite\"");
                engine->info.infinite = true;
                goto go_function_cleanup;
        }
        do {
                for (size_t i = 0; i < ELEMENTS_OF(go_functions); i++) {
                        if (strcmp(go_functions[i].string, token) == 0) {
                                LOG("go_function found token match");
                                go_functions[i].function(engine);
                                goto go_function_end;
                        }
                }
                if (strcmp(token, "perft") == 0) {
                        go_perft_function(engine);
                        unlock_mutex(&engine->lock);
                        return;
                }
                LOG("go_function did not find token match");

go_function_end:

        } while ((token = p_strtok_r(NULL, DELIM, &engine->parsing_ptr)) != NULL);

go_function_cleanup:

        unlock_mutex(&engine->lock);

        post_semaphore(&engine->task);
}

void stop_function(p_engine engine) {
        LOG("stop_function");

        (void)engine;

        engine->info.stop = true;
}

void ponderhit_function(p_engine engine) {
        LOG("ponderhit_function");

        engine->info.ponderhit = true;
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

                char *token = p_strtok_r(string, DELIM, &engine->parsing_ptr);
                if (token == NULL) {
                        LOG("uci received blank line");
                        continue;
                }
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

