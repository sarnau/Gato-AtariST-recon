#ifndef GATO_COPY_PROTECTION_MODEL_H
#define GATO_COPY_PROTECTION_MODEL_H

/* Host-only behavioral model for testing the hardware assembly boundaries. */
typedef struct CopyProtectionIO {
  unsigned char (*rom_version)(void);
  int (*seek_track_78)(void);
  int (*read_address_sector)(void);
  void (*drive_command)(int command);
  void (*delay_via_ticks)(int ticks);
  int (*measure_bytes_to_aa)(void);
  void (*write_footprint)(int index,unsigned char value);
  void (*debugger_guard)(void);
} CopyProtectionIO;

int copy_protection_model(const CopyProtectionIO *io);

#endif
