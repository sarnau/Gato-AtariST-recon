#include <assert.h>

#include "gato.h"

int main(void)
{
  ShipSlot ship = {0};
  short i;

  assert(ship_class_from_name_index(0) == FREIGHTER);
  assert(ship_class_from_name_index(24) == FREIGHTER);
  assert(ship_class_from_name_index(25) == TANKER);
  assert(ship_class_from_name_index(34) == TANKER);
  assert(ship_class_from_name_index(35) == TROOP_CARRIER);
  assert(ship_class_from_name_index(44) == TROOP_CARRIER);
  assert(ship_class_from_name_index(45) == PT_BOAT);
  assert(ship_class_from_name_index(64) == PT_BOAT);
  assert(ship_class_from_name_index(65) == DESTROYER);

  for (i = 0; i < SHIP_NAME_COUNT; ++i)
    ship_name_usage[i] = 0;
  ship.ship_class = TANKER;
  ship_name_usage[25] = 2;
  assert(assign_ship_name(&ship) == 26);
  assert(ship.name_index == 26 && ship.ship_class == TANKER);
  assert(ship_name_usage[26] == -1);
  release_names();
  assert(ship_name_usage[25] == 2);
  assert(ship_name_usage[26] == 0);
  return 0;
}
