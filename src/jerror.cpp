/*
 * IJG JPEG library v5, jerror.c: the simple error handler, cut down by the game: no exit(), no
 * stderr, and emit_message and format_message are empty.
 * Copyright (C) 1991-1994, Thomas G. Lane.
 * This file is part of the Independent JPEG Group's software, changed: see LICENSES/ijg/CHANGES.
 * For conditions of distribution and use, see the accompanying README file (LICENSES/ijg/README).
 */
#include "common.h"
#include "jpeg.h"

/* error_exit */
METHODDEF void
error_exit (j_common_ptr cinfo)
{
  /* Always display the message */
  (*cinfo->err->output_message) (cinfo);

  /* Let the memory manager delete any temp files before we die */
  jpeg_destroy(cinfo);
}

/* output_message */
METHODDEF void
output_message (j_common_ptr cinfo)
{
  char buffer[JMSG_LENGTH_MAX];

  /* Create the message */
  (*cinfo->err->format_message) (cinfo, buffer);
}

/* emit_message */
METHODDEF void
emit_message (j_common_ptr cinfo, int msg_level)
{
}

/* format_message */
METHODDEF void
format_message (j_common_ptr cinfo, char * buffer)
{
}

/* reset_error_mgr */
METHODDEF void
reset_error_mgr (j_common_ptr cinfo)
{
  cinfo->err->num_warnings = 0;
  /* trace_level is not reset since it is an application-supplied parameter */
  cinfo->err->msg_code = 0;	/* may be useful as a flag for "no error" */
}

/* jpeg_std_error */
GLOBAL struct jpeg_error_mgr *
jpeg_std_error (struct jpeg_error_mgr * err)
{
  err->error_exit = error_exit;
  err->emit_message = emit_message;
  err->output_message = output_message;
  err->format_message = format_message;
  err->reset_error_mgr = reset_error_mgr;

  err->trace_level = 0;		/* default = no tracing */
  err->num_warnings = 0;	/* no warnings emitted yet */
  err->msg_code = 0;		/* may be useful as a flag for "no error" */

  /* Initialize message table pointers */
  err->jpeg_message_table = jpeg_std_message_table;
  err->last_jpeg_message = (int) JMSG_LASTMSGCODE - 1;

  err->addon_message_table = NULL;
  err->first_addon_message = 0;	/* for safety */
  err->last_addon_message = 0;

  return err;
}

const char *const jpeg_std_message_table[] = {
    "Bogus message code %d",
    "Sorry, there are legal restrictions on arithmetic coding",
    "ALIGN_TYPE is wrong, please fix",
    "MAX_ALLOC_CHUNK is wrong, please fix",
    "Bogus buffer control mode",
    "Invalid component ID %d in SOS",
    "IDCT output block size %d not supported",
    "Bogus input colorspace",
    "Bogus JPEG colorspace",
    "Bogus marker length",
    "Sampling factors too large for interleaved scan",
    "Invalid memory pool code %d",
    "Unsupported JPEG data precision %d",
    "Bogus sampling factors",
    "Improper call to JPEG library in state %d",
    "Bogus virtual array access",
    "Buffer passed to JPEG library is too small",
    "Suspension not allowed here",
    "CCIR601 sampling not implemented yet",
    "Too many color components: %d, max %d",
    "Unsupported color conversion request",
    "Bogus DAC index %d",
    "Bogus DAC value 0x%x",
    "Bogus DHT counts",
    "Bogus DHT index %d",
    "Bogus DQT index %d",
    "Empty JPEG image (DNL not supported)",
    "Read from EMS failed",
    "Write to EMS failed",
    "Didn't expect more than one scan",
    "Input file read error",
    "Output file write error --- out of disk space?",
    "Fractional sampling not implemented yet",
    "Huffman code size table overflow",
    "Missing Huffman code table entry",
    "Maximum supported image dimension is %u pixels",
    "Empty input file",
    "Premature end of input file",
    "Unsupported JFIF revision number %d.%02d",
    "Not implemented yet",
    "Requested feature was omitted at compile time",
    "Backing store not supported",
    "Huffman table 0x%02x was not defined",
    "JPEG datastream contains no image",
    "Quantization table 0x%02x was not defined",
    "Not a JPEG file: starts with 0x%02x 0x%02x",
    "Insufficient memory (case %d)",
    "Cannot quantize more than %d color components",
    "Cannot quantize to fewer than %d colors",
    "Cannot quantize to more than %d colors",
    "Invalid JPEG file structure: two SOF markers",
    "Invalid JPEG file structure: missing SOS marker",
    "Unsupported JPEG process: SOF type 0x%02x",
    "Invalid JPEG file structure: two SOI markers",
    "Invalid JPEG file structure: SOS before SOF",
    "Failed to create temporary file %s",
    "Read failed on temporary file",
    "Seek failed on temporary file",
    "Write failed on temporary file --- out of disk space?",
    "Application transferred too few scanlines",
    "Unsupported marker type 0x%02x",
    "Virtual array controller messed up",
    "Image too wide for this implementation",
    "Read from XMS failed",
    "Write to XMS failed",
    "Copyright (C) 1994, Thomas G. Lane",
    "5  24-Sep-94",
    "Caution: quantization tables are too coarse for baseline JPEG",
    "Adobe APP14 marker: version %d, flags 0x%04x 0x%04x, transform %d",
    "Unknown APP0 marker (not JFIF), length %u",
    "Unknown APP14 marker (not Adobe), length %u",
    "Define Arithmetic Table 0x%02x: 0x%02x",
    "Define Huffman Table 0x%02x",
    "Define Quantization Table %d  precision %d",
    "Define Restart Interval %u",
    "Freed EMS handle %u",
    "Obtained EMS handle %u",
    "End Of Image",
    "        %3d %3d %3d %3d %3d %3d %3d %3d",
    "JFIF APP0 marker, density %dx%d  %d",
    "Warning: thumbnail image size does not match data length %u",
    "Warning: unknown JFIF revision number %d.%02d",
    "    with %d x %d thumbnail image",
    "Skipping marker 0x%02x, length %u",
    "Unexpected marker 0x%02x",
    "        %4u %4u %4u %4u %4u %4u %4u %4u",
    "Quantizing to %d = %d*%d*%d colors",
    "Quantizing to %d colors",
    "Selected %d colors for quantization",
    "At marker 0x%02x, recovery action %d",
    "RST%d",
    "Smoothing not supported with nonstandard sampling ratios",
    "Start Of Frame 0x%02x: width=%u, height=%u, components=%d",
    "    Component %d: %dhx%dv q=%d",
    "Start of Image",
    "Start Of Scan: %d components",
    "    Component %d: dc=%d ac=%d",
    "Closed temporary file %s",
    "Opened temporary file %s",
    "Unrecognized component IDs %d %d %d, assuming YCbCr",
    "Freed XMS handle %u",
    "Obtained XMS handle %u",
    "Unknown Adobe color transform code %d",
    "Corrupt JPEG data: %u extraneous bytes before marker 0x%02x",
    "Corrupt JPEG data: premature end of data segment",
    "Corrupt JPEG data: bad Huffman code",
    "Premature end of JPEG file",
    "Corrupt JPEG data: found marker 0x%02x instead of RST%d",
    "Invalid SOS parameters for sequential JPEG",
    "Application transferred too many scanlines",
    NULL,
    NULL,
};
