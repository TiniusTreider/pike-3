#include "helpers.h"

p_square invert_square(p_square square)
{
        return 63 - square;
}

p_square file_rank_square(p_square file, p_square rank)
{
        return file + rank * 8;
}

