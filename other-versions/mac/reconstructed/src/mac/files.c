/* Macintosh parameter-block file wrappers from CODE1:5E70-5F46. */

#include "../gato.h"

static void clear_io_param(IOParam *parameters)
{
  byte *bytes;
  short index;

  bytes = (byte *)parameters;
  for (index = 0; index < (short)sizeof(IOParam); index++) {
    bytes[index] = 0;
  }
}

short fs_open(char *name,short volume_ref,short *file_ref)
{
  IOParam parameters;
  short error;

  clear_io_param(&parameters);
  parameters.io_name_ptr = CtoPStr(name);
  parameters.io_vref_num = volume_ref;
  parameters.io_permssn = 3;
  error = PBOpen(&parameters,false);
  *file_ref = parameters.io_ref_num;
  PtoCStr(name);
  return error;
}

short fs_read(short file_ref,unsigned long count,void *buffer)
{
  IOParam parameters;

  clear_io_param(&parameters);
  parameters.io_ref_num = file_ref;
  parameters.io_req_count = (MacLong)count;
  parameters.io_buffer = buffer;
  PBRead(&parameters,false);
  return parameters.io_result;
}

short fs_write(short file_ref,unsigned long count,void *buffer)
{
  IOParam parameters;

  clear_io_param(&parameters);
  parameters.io_ref_num = file_ref;
  parameters.io_req_count = (MacLong)count;
  parameters.io_buffer = buffer;
  return PBWrite(&parameters,false);
}

short fs_close(short file_ref)
{
  IOParam parameters;

  clear_io_param(&parameters);
  parameters.io_ref_num = file_ref;
  return PBClose(&parameters,false);
}

short set_file_position(short file_ref,short position_mode,long offset)
{
  IOParam parameters;

  clear_io_param(&parameters);
  parameters.io_ref_num = file_ref;
  parameters.io_pos_mode = position_mode;
  parameters.io_pos_offset = (MacLong)offset;
  PBSetFPos(&parameters,false);
  return parameters.io_result;
}
