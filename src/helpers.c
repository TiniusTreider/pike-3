#include "helpers.h"

p_square file_rank_square(p_square file, p_square rank)
{
        return file + rank * 8;
}

p_square invert_square(p_square square)
{
        return file_rank_square(FILE_OF(square), 7 - RANK_OF(square));
}


