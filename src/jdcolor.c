/*
 * IJG JPEG library v5, jdcolor.c: the output colorspace conversion routines.
 * The game leaves every one of them empty: jdmerge.c converts and upsamples in one step.
 * Copyright (C) 1991-1994, Thomas G. Lane.
 * This file is part of the Independent JPEG Group's software, changed: see LICENSES/ijg/CHANGES.
 * For conditions of distribution and use, see the accompanying README file (LICENSES/ijg/README).
 */
#include "common.h"
#include "jpeg.h"

/* ycc_rgb_start */
METHODDEF void
ycc_rgb_start (j_decompress_ptr cinfo)
{
}

/* ycc_rgb_convert */
METHODDEF void
ycc_rgb_convert (j_decompress_ptr cinfo,
		 JSAMPIMAGE input_buf, JDIMENSION input_row,
		 JSAMPARRAY output_buf, int num_rows)
{
}

/* null_convert */
METHODDEF void
null_convert (j_decompress_ptr cinfo,
	      JSAMPIMAGE input_buf, JDIMENSION input_row,
	      JSAMPARRAY output_buf, int num_rows)
{
}

/* grayscale_convert */
METHODDEF void
grayscale_convert (j_decompress_ptr cinfo,
		   JSAMPIMAGE input_buf, JDIMENSION input_row,
		   JSAMPARRAY output_buf, int num_rows)
{
}

/* ycck_cmyk_convert */
METHODDEF void
ycck_cmyk_convert (j_decompress_ptr cinfo,
		   JSAMPIMAGE input_buf, JDIMENSION input_row,
		   JSAMPARRAY output_buf, int num_rows)
{
}

/* null_method */
METHODDEF void
null_method (j_decompress_ptr cinfo)
{
}

/* jinit_color_deconverter */
GLOBAL void
jinit_color_deconverter (j_decompress_ptr cinfo)
{
}
