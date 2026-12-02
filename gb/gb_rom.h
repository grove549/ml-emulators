#ifndef GB6D_ROM_H
#define GB6D_ROM_H

#include <fio-ml.h>

#define GB6D_ROM_DIRECTORY "ML/GB/"
#define GB6D_MAX_ROMS 32

struct gb6d_rom_list
{
    char names[GB6D_MAX_ROMS][FIO_MAX_PATH_LENGTH];
    int count;
    int directory_found;
};

int gb6d_rom_scan(struct gb6d_rom_list *list);
int gb6d_rom_validate(const char *path);
unsigned int gb6d_rom_name_id(const char *name);
int gb6d_rom_find_id(const struct gb6d_rom_list *list, unsigned int id);
int gb6d_rom_make_path(char *path, unsigned int size, const char *name);

#endif


