/* Ship-name allocation recovered from Macintosh CODE9. */

#include "gato.h"

ShipClass ship_class_from_name_index(int name_index)
{
  if (name_index < 25)
    return FREIGHTER;
  if (name_index < 35)
    return TANKER;
  if (name_index < 45)
    return TROOP_CARRIER;
  if (name_index < 65)
    return PT_BOAT;
  return DESTROYER;
}

int assign_ship_name(ShipSlot *ship)
{
  int name_index;

  name_index = 0;
  switch (ship->ship_class) {
  case PT_BOAT:
    name_index = 45;
    break;
  case DESTROYER:
    name_index = 65;
    break;
  case FREIGHTER:
    name_index = 0;
    break;
  case TROOP_CARRIER:
    name_index = 35;
    break;
  case TANKER:
    name_index = 25;
    break;
  }

  while (ship_name_usage[name_index] != 0) {
    ++name_index;
    if (name_index == SHIP_NAME_COUNT)
      name_index = 0;
  }
  ship_name_usage[name_index] = -1;
  ship->ship_class = ship_class_from_name_index(name_index);
  ship->name_index = name_index;
  return name_index;
}

void release_names(void)
{
  int i;

  for (i = 0; i < SHIP_NAME_COUNT; ++i) {
    if (ship_name_usage[i] == -1)
      ship_name_usage[i] = 0;
  }
}
