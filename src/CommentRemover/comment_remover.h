#pragma once
#include "../defines.h"

#include <stdio.h>

/*
 * Removes comment lines from src.
 *
 * Prints non-comment lines to stdout, and also writes to dst if dst != NULL.
 *
 * Usage:
 *   remove_comments(src_file, dst_file);
 */

extern void remove_comments(FILE* src, FILE* dst);