#include <assert.h>

#include "gato.h"

static long positioned_at;
static unsigned long read_sizes[2];
static unsigned long write_sizes[2];
static short read_count;
static short write_count;
static short open_count;
static short close_count;

short fs_open(char *name,short volume,short *file_ref)
{
  assert(name[0] == 'M' && name[7] == ' ' && name[8] == 'F');
  assert(volume == 0);
  *file_ref = 9;
  ++open_count;
  return 0;
}
short set_file_position(short file_ref,short mode,long offset)
{
  assert(file_ref == 9 && mode == 1);
  positioned_at = offset;
  return 0;
}
short fs_read(short file_ref,unsigned long count,void *buffer)
{
  assert(file_ref == 9 && buffer != 0);
  read_sizes[read_count++] = count;
  return 0;
}
short fs_write(short file_ref,unsigned long count,void *buffer)
{
  assert(file_ref == 9 && buffer != 0);
  write_sizes[write_count++] = count;
  return 0;
}
short fs_close(short file_ref)
{
  assert(file_ref == 9);
  ++close_count;
  return 0;
}

static void reset_io(void)
{
  read_count = 0;
  write_count = 0;
  positioned_at = -1;
}

int main(void)
{
  MissionHeader header = {0};
  ShipSlot ships[8] = {{0}};

  read_mission_header(&header,3);
  assert(positioned_at == 4400 && read_count == 1);
  assert(read_sizes[0] == 264);
  reset_io();

  load_mission(&header,ships,2);
  assert(positioned_at == 2200 && read_count == 2);
  assert(read_sizes[0] == 264 && read_sizes[1] == 1936);
  reset_io();

  write_mission(&header,ships,4);
  assert(positioned_at == 6600 && write_count == 2);
  assert(write_sizes[0] == 264 && write_sizes[1] == 1936);
  reset_io();

  read_ship_slot(&ships[0],5,3);
  assert(positioned_at == 8800 + 264 + 484);
  assert(read_count == 1 && read_sizes[0] == 242);
  reset_io();

  write_ship_slot(&ships[0],1,8);
  assert(positioned_at == 264 + 1694);
  assert(write_count == 1 && write_sizes[0] == 242);
  assert(open_count == 5 && close_count == 5);
  return 0;
}
