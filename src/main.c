#include "engine.h"
#include "uci.h"

int main(void)
{
        p_engine pike = init_engine();

        uci(pike);

        clean_engine(pike);

        return 0;
}

