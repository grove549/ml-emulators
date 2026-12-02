#ifndef NES6D_ROM_H
#define NES6D_ROM_H

#include <fio-ml.h>

#define NES6D_ROM_DIRECTORY "ML/NES/"
#define NES6D_MAX_ROMS 32

struct nes6d_rom_list
{
    char names[NES6D_MAX_ROMS][FIO_MAX_PATH_LENGTH];
    int count;
    int directory_found;
};

int nes6d_rom_scan(struct nes6d_rom_list *list);
int nes6d_rom_validate_ines(const char *path);
unsigned int nes6d_rom_name_id(const char *name);
int nes6d_rom_find_id(const struct nes6d_rom_list *list, unsigned int id);
int nes6d_rom_make_path(char *path, unsigned int size, const char *name);

#endif

