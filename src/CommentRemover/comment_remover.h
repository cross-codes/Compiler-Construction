#pragma once
#include "../defines.h"

#include <stdio.h>

#include "../DoubleBuffer/input_reader_t.h"

/*
 * Removes comment lines from src.
 *
 * Prints non-comment lines to stdout, and also writes to dst if dst != NULL.
 *
 * Usage:
 *   remove_comments(src_file, dst_file);
 */

extern void remove_comments(input_reader_t* ir, FILE* dst);