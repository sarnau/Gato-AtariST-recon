/* Fixed-record Mission File access recovered from Macintosh CODE9. */

#include "gato.h"

#define MISSION_RECORD_SIZE 2200L
#define MISSION_SHIP_COUNT 8

static char mission_file_name[] = "Mission File";

static long mission_offset(short mission_number)
{
  return (long)(mission_number - 1) * MISSION_RECORD_SIZE;
}

void read_mission_header(MissionHeader *header,short mission_number)
{
  short file_ref;

  fs_open(mission_file_name,0,&file_ref);
  set_file_position(file_ref,1,mission_offset(mission_number));
  fs_read(file_ref,sizeof(MissionHeader),header);
  fs_close(file_ref);
}

void write_mission(MissionHeader *header,ShipSlot *ships,
                   short mission_number)
{
  short file_ref;

  fs_open(mission_file_name,0,&file_ref);
  set_file_position(file_ref,1,mission_offset(mission_number));
  fs_write(file_ref,sizeof(MissionHeader),header);
  fs_write(file_ref,sizeof(ShipSlot) * MISSION_SHIP_COUNT,ships);
  fs_close(file_ref);
}

void load_mission(MissionHeader *header,ShipSlot *ships,
                  short mission_number)
{
  short file_ref;

  fs_open(mission_file_name,0,&file_ref);
  set_file_position(file_ref,1,mission_offset(mission_number));
  fs_read(file_ref,sizeof(MissionHeader),header);
  fs_read(file_ref,sizeof(ShipSlot) * MISSION_SHIP_COUNT,ships);
  fs_close(file_ref);
}

void write_mission_header(MissionHeader *header,short mission_number)
{
  short file_ref;

  fs_open(mission_file_name,0,&file_ref);
  set_file_position(file_ref,1,mission_offset(mission_number));
  fs_write(file_ref,sizeof(MissionHeader),header);
  fs_close(file_ref);
}

void read_ship_slot(ShipSlot *ship,short mission_number,short slot)
{
  short file_ref;
  long offset;

  offset = mission_offset(mission_number) + sizeof(MissionHeader) +
           (long)(slot - 1) * sizeof(ShipSlot);
  fs_open(mission_file_name,0,&file_ref);
  set_file_position(file_ref,1,offset);
  fs_read(file_ref,sizeof(ShipSlot),ship);
  fs_close(file_ref);
}

void write_ship_slot(ShipSlot *ship,short mission_number,short slot)
{
  short file_ref;
  long offset;

  offset = mission_offset(mission_number) + sizeof(MissionHeader) +
           (long)(slot - 1) * sizeof(ShipSlot);
  fs_open(mission_file_name,0,&file_ref);
  set_file_position(file_ref,1,offset);
  fs_write(file_ref,sizeof(ShipSlot),ship);
  fs_close(file_ref);
}
