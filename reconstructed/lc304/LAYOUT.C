#include "gato.h"

extern int printf();

void main()
{
    printf("int=%ld short=%ld ptr=%ld\n", (long)sizeof(int),
           (long)sizeof(short), (long)sizeof(void *));
    printf("Rect=%ld Point=%ld MFDB=%ld\n", (long)sizeof(struct Rect),
           (long)sizeof(struct Point), (long)sizeof(struct MFDB));
    printf("MenuItem=%ld Menu=%ld\n",
           (long)sizeof(struct MenuItem), (long)sizeof(struct Menu));
    printf("GrafPort=%ld QDGlobals=%ld\n",
           (long)sizeof(struct GrafPort), (long)sizeof(struct QDGlobals));
    printf("SubSettings=%ld ShipSettings=%ld MissionProgress=%ld\n",
           (long)sizeof(struct SubSettings), (long)sizeof(struct ShipSettings),
           (long)sizeof(struct MissionProgress));
    printf("SubCondition=%ld GameStatus=%ld GameState=%ld\n",
           (long)sizeof(struct SubCondition), (long)sizeof(struct GameStatus),
           (long)sizeof(struct GameState));
}
