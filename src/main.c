#include "engine.h"
#include "uci.h"

#include "log.h"

int main(void)
{
        LOG("main");

        p_engine pike = init_engine();

        uci(pike);

        clean_engine(pike);

        return 0;
}

