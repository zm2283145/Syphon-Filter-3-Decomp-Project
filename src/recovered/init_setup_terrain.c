/* Adapted from SF2 src/recovered/sf2_setup_terrain.c (a285b07e).
 *
 * MIT License
 *
 * Copyright (c) 2026 Timur Gagiev
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */
#include "sf2/recovered.h"
typedef struct {
    uint8_t *model_00;
    uint32_t *blocks_04[4];
    uint8_t pad_14[44];
} SfTerrSectorEntry;

/* BIN/INIT.OVL +0xA0D0, between FixupTerrain and WeaponInit.
 * The PS1 compiler needs fixed registers and empty constraints to preserve
 * load scheduling. The arithmetic and memory operations are C. */
#ifdef SF_PS1_MATCHING
#define TERRAIN_REG(name) __asm__(name)
#define TERRAIN_KEEP(x) __asm__("" : "=r"(x) : "0"(x))
#else
#define TERRAIN_REG(name)
#define TERRAIN_KEEP(x) ((void)0)
#endif

void SetupTerrain(int32_t sectorsPerBlock, uint8_t preload)
{
    typedef struct {
        uint32_t pad_00;
        int32_t count;
        uint32_t range_offset, names_offset, data_offset;
    } TerrainHeader;
    typedef struct {
        char *name;
        uint8_t cd[4];
        uint8_t blocks, sector, source_sector, pad_0b;
        uint16_t data_size;
        uint16_t pad_0e;
    } SectorInfo;
    typedef struct {
        uint32_t address;
        uint8_t *model;
        SectorInfo *info;
        int32_t sector, state;
    } CacheBlock;
    extern int32_t gSectorsPerBlock, gTerrSectorCount, gNumTerrainDataBlocks;
    extern int32_t terrainLoadMode, gTerrainCacheFreeBlocks, gTerrainCacheInactiveBlocks;
    extern SectorInfo *gSectorMap;
    extern SfTerrSectorEntry *gTerrSector;
    extern TerrainHeader *terrainHeader;
    extern CacheBlock *gTerrainCache;
    extern uint32_t terrainCacheBase;
    extern uint8_t *gLevData, *gLevelLoadHeader;
    extern uint8_t gCameraArray[], gEGSIdentityMatrix[];
    extern char terrainHogPath[], terrainHogFormat[];
    extern int16_t sf_level_index_8012E2C4;
    extern char *gLevelNames[];
    extern int32_t sprintf(char *, const char *, ...);
    extern uint32_t strlen(const char *);
    extern char *strchr(const char *, int32_t);
    extern uint32_t EGSAnimSimpleCreate(SfAddress, SfAddress, uint32_t, SfAddress *);
    extern void TerrainStreamCallback(SfStreamRequestView *);
    extern void DeactivateSector(int32_t);
    struct {
        SfCdFileInfo found;
        SfAddress handle;
        uint32_t pad_1c;
        SfStreamRequestView request;
        uint32_t pad_40[2];
        volatile int32_t savedBlockSize;
        uint32_t pad_4c;
        volatile uint8_t savedPreload;
        uint32_t pad_54;
        uint32_t cdStart;
        uint32_t pad_5c;
        SfCdFileInfo *volatile location;
        uint32_t pad_64;
        uint8_t *residentSectors;
        uint32_t pad_6c;
        uint8_t resident;
        uint8_t pad_71[47];
    } scratch;
    TerrainHeader *header;
    register uint32_t *ranges TERRAIN_REG("$18");
    register uint32_t *range TERRAIN_REG("$20");
    char *name;
    register int32_t count TERRAIN_REG("$23");
    register int32_t i TERRAIN_REG("$17");
    int32_t largest;

    {
        register const char *path TERRAIN_REG("$16") = terrainHogPath;
        register int32_t blockSize TERRAIN_REG("$15");
        int32_t index;
        register uint8_t *levelData TERRAIN_REG("$2");
        uint8_t *residents;
        register char *destination TERRAIN_REG("$4");
        const char *format;
        register uint8_t savedPreload TERRAIN_REG("$5") = preload;
        register int32_t loadMode TERRAIN_REG("$2");
        scratch.savedBlockSize = sectorsPerBlock;
        blockSize = scratch.savedBlockSize;
        index = sf_level_index_8012E2C4;
#ifdef SF_PS1_MATCHING
        __asm__("" : "=r"(blockSize), "=r"(index) : "0"(blockSize), "1"(index));
#endif
        loadMode = 5;
        terrainLoadMode = loadMode;
        levelData = gLevData;
        TERRAIN_KEEP(levelData);
        destination = (char *)path;
        scratch.savedPreload = savedPreload;
        format = terrainHogFormat;
        scratch.handle = 0;
        {
            const char *argument;
#ifdef SF_PS1_MATCHING
            __asm__ volatile("" : "=m"(scratch.handle) : "m"(scratch.handle));
#endif
            argument = gLevelNames[index];
            residents = levelData + 0x78;
            gSectorsPerBlock = blockSize;
            scratch.residentSectors = residents;
            sprintf(destination, format, argument);
        }
        scratch.location = EGSFileSearchCD(&scratch.found, path);
        {
            uint32_t cdStart = CdPosToInt(scratch.location->location.byte);
            const char *hogName = path;
            uint32_t mode = 0;
            SfAddress *handle = &scratch.handle;
            scratch.cdStart = cdStart;
            EGSHogOpenDirectoryOnly(hogName, mode, handle);
        }
    }
    /* The directory stores offsets relative to the start of the HOG. */
    largest = 0;
    {
        register SfAddress handle TERRAIN_REG("$2") = scratch.handle;
        TERRAIN_KEEP(handle);
        header = (TerrainHeader *)(uintptr_t)handle;
    }
    {
        register uint32_t namesOffset TERRAIN_REG("$2") = header->names_offset;
        count = header->count;
        i = 0;
        terrainHeader = header;
#ifdef SF_PS1_MATCHING
        __asm__ volatile("" : : "m"(terrainHeader));
#endif
        name = (char *)header + namesOffset;
    }
    {
        register uint32_t rangesOffset TERRAIN_REG("$2") = header->range_offset;
        int32_t infoBytes;
        infoBytes = count * 16;
        ranges = (uint32_t *)((uint8_t *)header + rangesOffset);
        gSectorMap = (SectorInfo *)(uintptr_t)EGSMemMalloc(infoBytes);
    }
    {
        int32_t sectorBytes;
        TERRAIN_KEEP(count);
        sectorBytes = count * sizeof(*gTerrSector);
        gTerrSector = (SfTerrSectorEntry *)(uintptr_t)EGSMemMalloc(sectorBytes);
    }

    {
        register uint8_t *state TERRAIN_REG("$16") = gCameraArray;
        gTerrSectorCount = count;
        if (count > 0) {
            do {
                ((uint8_t *)((uintptr_t)state + (uintptr_t)i))[0x13d] = 0;
            } while (++i < gTerrSectorCount);
        }
    }

    /* Convert byte ranges to CD positions and mark resident models. */
    i = 0;
    if (count > 0) {
        range = ranges;
        do {
            SectorInfo *info;
            register SectorInfo *base TERRAIN_REG("$2") = gSectorMap;
            register uint32_t infoOffset TERRAIN_REG("$3");
            register uint32_t first TERRAIN_REG("$19");
            uint32_t limit;
            register uint32_t bytes TERRAIN_REG("$4");
            register int32_t stride TERRAIN_REG("$5");
            uint8_t *scan;
            register uint32_t material TERRAIN_REG("$18");
            char *extension;
            uint32_t *flags;

            infoOffset = (uint32_t)i << 4;

            scratch.resident = 0;
            first = range[0];
            TERRAIN_KEEP(first);
            info = (SectorInfo *)((uint8_t *)base + infoOffset);
            if (i == count - 1) {
                register SfCdFileInfo *location TERRAIN_REG("$15") = scratch.location;
                register uint32_t fileBytes TERRAIN_REG("$3");
                TERRAIN_KEEP(location);
                fileBytes = location->size;
                {
                    register uint32_t dataOffset TERRAIN_REG("$2") = header->data_offset;
                    limit = fileBytes - dataOffset;
                }
                goto have_limit;
            }
            goto next_range;
    mark_resident:
            {
                register int32_t resident TERRAIN_REG("$15") = 1;
                scratch.resident = resident;
                goto scanned_residents;
            }
    next_range:
            limit = range[1];
    have_limit:
            {
                register uint32_t dataOffset TERRAIN_REG("$4");
                register uint32_t cdStart TERRAIN_REG("$15");
                uint8_t *position = info->cd;

                dataOffset = header->data_offset;
                cdStart = scratch.cdStart;
                dataOffset = (first + dataOffset) >> 11;
                dataOffset = cdStart + dataOffset;
                CdIntToPos(dataOffset, position);
            }
            bytes = first + 1;
            stride = gSectorsPerBlock;
            bytes = limit - bytes;
            {
                register uint32_t blocks TERRAIN_REG("$2") = bytes / ((uint32_t)stride << 11) + 1;
                register int32_t blockCount TERRAIN_REG("$15") = blocks * stride;
                register uint8_t *end TERRAIN_REG("$5");
                uint32_t sectorIndex;
                register int32_t sentinel TERRAIN_REG("$15");
                scan = scratch.residentSectors;
                info->name = name;
                info->data_size = bytes;
                info->sector = i;
                info->source_sector = i;
                end = scan + 16;
                info->blocks = blockCount;
                material = *(uint8_t *)name;
                do {

                    sectorIndex = *scan;
                    sentinel = 255;
                    if (sectorIndex == (uint32_t)sentinel)
                        goto scanned_residents;
                    scan++;
                    if (sectorIndex == (uint32_t)i)
                        goto mark_resident;
                } while ((int32_t)(uintptr_t)scan < (int32_t)(uintptr_t)end);
            }
    scanned_residents:
            name += strlen(name) + 1;
            extension = strchr(info->name, '.');
            if (extension)
                *extension = '\0';
            EGSAnimSimpleCreate((SfAddress)-1, (SfAddress)(uintptr_t)gEGSIdentityMatrix,
                                0x01000000, (SfAddress *)&gTerrSector[i].model_00);
            {
                uint8_t *currentModel = gTerrSector[i].model_00;
                currentModel[11] |= 0x40;
            }
            {
                register uint32_t mask TERRAIN_REG("$3");
                uint32_t resident;
                resident = scratch.resident;
                mask = 0x20000;
                if (resident) {
                    uint8_t *currentModel = gTerrSector[i].model_00;
                    uint8_t *metadata;
                    metadata = *(uint8_t **)(currentModel + 16);
                    flags = (uint32_t *)(metadata + 40);
                    *flags |= mask;
                }
            }
            {
                register uint32_t materialByte TERRAIN_REG("$4");
                {
                    uint32_t check = material - 56;
                    if (check >= 2)
                        continue;
                }
                materialByte = (uint8_t)material;
                {
                    uint8_t *currentModel;
                    uint8_t *metadata;
                    uint32_t glow;
                    register uint32_t attr TERRAIN_REG("$2");
                    register int32_t bright TERRAIN_REG("$3");

                    currentModel = gTerrSector[i].model_00;
                    bright = 57;

                    metadata = *(uint8_t **)(currentModel + 16);
                    if (materialByte == bright) {
                        attr = *(uint32_t *)(metadata + 40);
                        glow = 0x200000;
                    } else {
                        glow = 0x100000;
                        attr = *(uint32_t *)(metadata + 40);
                    }
                    *(uint32_t *)(metadata + 40) = attr | glow;
                }
            }
        } while (++i, ++range, i < count);
    }

#ifdef SF_PS1_MATCHING
    __asm__ volatile("" : "=r"(count) : "0"(count));
#endif
    /* Reserve enough cache blocks for the largest sector and neighbor set. */
    i = 0;
    if (count > 0) {
        int32_t listEnd = 255;
        int32_t skip = 254;
        uint32_t listOffset = 0x90;
        uint8_t *neighborLists;
        SectorInfo *sectorInfo;
        int32_t stride;
        SectorInfo *info;
        neighborLists = gLevData;
        sectorInfo = gSectorMap;
        stride = gSectorsPerBlock;
        info = sectorInfo;
        do {
            int32_t needed;
            register int32_t currentBlocks TERRAIN_REG("$2") = info->blocks / stride;
            uint8_t *neighbors;
            int32_t j;
            uint32_t neighbor;

            neighbors = neighborLists + listOffset;
            j = 0;
            neighbor = *neighbors;
            needed = currentBlocks;
            if (neighbor != (uint32_t)listEnd) {
                int32_t end = 255;
                do {
                    int32_t belowLimit = j < 14;
                    uint32_t sector;
                    if (!belowLimit)
                        break;
                    sector = (uint8_t)neighbor;
                    if (sector != (uint32_t)skip) {
                        SectorInfo *indexed;

                        indexed = sectorInfo + sector;
                        needed += indexed->blocks / stride;
                    }
                    neighbors++;
                    neighbor = *neighbors;
                    j++;
                } while (neighbor != (uint32_t)end);
            }
            {
                register int32_t shifted TERRAIN_REG("$2") = (uint32_t)needed << 16;
                int32_t narrowed;

                narrowed = shifted >> 16;
                if (narrowed > largest)
                    largest = narrowed;
            }
            info++;
            listOffset += 16;
        } while (++i < count);
    }

    gNumTerrainDataBlocks = largest;
    gTerrainCacheFreeBlocks = largest;
    gTerrainCacheInactiveBlocks = largest;
    {
        CacheBlock *blocks =
            (CacheBlock *)(uintptr_t)EGSMemMalloc(largest * sizeof(*blocks));
        uint8_t *resource = gLevelLoadHeader;
        register uint32_t addr TERRAIN_REG("$3");
        uint32_t base;
        addr = *(uint32_t *)(resource + 0x30);
        base = *(uint32_t *)(resource + 8);
        *(CacheBlock *volatile *)&gTerrainCache = blocks;

#ifdef SF_PS1_MATCHING
        __asm__("" : "=r"(addr) : "0"(addr), "m"(gTerrainCache) : "$17");
#endif
        addr += base;

        terrainCacheBase = addr;
        i = 0;
        if (largest > 0) {
            int32_t unused = -1;
            int32_t free = 1;
            register int32_t sectors TERRAIN_REG("$15");
            register CacheBlock *block TERRAIN_REG("$5");
            register uint32_t blockSize TERRAIN_REG("$4");
            sectors = scratch.savedBlockSize;
            block = blocks;
            blockSize = (uint32_t)sectors << 11;
            do {
                block->address = addr;
                addr += blockSize;
                block->model = 0;
                block->info = 0;
                block->sector = unused;
                block->state = free;
#ifdef SF_PS1_MATCHING
                __asm__ volatile("" : "=r"(i) : "0"(i), "m"(block->state));
#endif
                i++;
                block++;
            } while (i < largest);
        }
    }

    /* Consecutive copies of a sector id supply its successive blocks.
     * Finalize each model once, including the last run in the list. */
    if (scratch.savedPreload) {
        uint32_t previous = 254;
        int32_t slot = 0;
        uint8_t *resource = gLevelLoadHeader;
        register uint32_t index TERRAIN_REG("$17") = 0;
        uint32_t entries = *(uint32_t *)(resource + 0x34);
        register uint32_t previousIndex TERRAIN_REG("$16");
        uint8_t *listBase;
        listBase = resource + 0x38;
        if (entries) {
            uint8_t *list = listBase;
            uint32_t cacheOffset = 0;
            do {
                uint32_t sector;
                register uint32_t sectorIndex TERRAIN_REG("$5");
                CacheBlock *block;
                register CacheBlock *cache TERRAIN_REG("$2");
                register int32_t free TERRAIN_REG("$3");
                register uint32_t sectorOffset TERRAIN_REG("$19");
                register uint32_t infoOffset TERRAIN_REG("$4");
                register int32_t loading TERRAIN_REG("$2");
                SfTerrSectorEntry *entry;
                previousIndex = (uint8_t)previous;
                cache = gTerrainCache;
                TERRAIN_KEEP(cache);
                sector = *list;
                TERRAIN_KEEP(sector);
                free = gTerrainCacheFreeBlocks;

                TERRAIN_KEEP(free);
                block = (CacheBlock *)((uint8_t *)cache + cacheOffset);
                TERRAIN_KEEP(block);
                sectorIndex = (uint8_t)sector;

                loading = -1;
                infoOffset = sectorIndex << 4;
                *(volatile int32_t *)&block->state = loading;
                {
                    SectorInfo *infoBase;
                    register SfTerrSectorEntry *sectorBase TERRAIN_REG("$3");
                    infoBase = gSectorMap;
                    free--;
                    gTerrainCacheFreeBlocks = free;
                    sectorBase = gTerrSector;
                    sectorOffset = sectorIndex << 6;
                    block->sector = sectorIndex;
#ifdef SF_PS1_MATCHING
                    __asm__("" : "=r"(infoBase), "=r"(sectorBase) : "0"(infoBase), "1"(sectorBase), "m"(block->sector));
#endif
                    infoBase = (SectorInfo *)((uint8_t *)infoBase + infoOffset);
                    sectorBase = (SfTerrSectorEntry *)(sectorOffset + (uintptr_t)sectorBase);
                    *(SectorInfo *volatile *)&block->info = infoBase;
                    entry = sectorBase;
                }
                gTerrainCacheInactiveBlocks--;
                block->model = entry->model_00;
                if (sectorIndex != previousIndex) {
                    if (previousIndex != 254) {
                        scratch.request.context = previousIndex;
                        TerrainStreamCallback(&scratch.request);
                        DeactivateSector(previousIndex);
                    }
                    slot = 0;
                    {
                        register uint32_t mask TERRAIN_REG("$4") = 0x7fffffff;
                        register SfTerrSectorEntry *base TERRAIN_REG("$2");
                        base = gTerrSector;
                        {
                            uint8_t *model;
                            uint32_t address;
                            uint8_t *metadata;

                            previous = sector;
                            base = (SfTerrSectorEntry *)(sectorOffset + (uintptr_t)base);

                            model = base->model_00;
                            address = block->address;
                            metadata = *(uint8_t **)(model + 16);
                            *(uint32_t *)(metadata + 32) = address & mask;
                        }
                    }
                } else {
                    slot++;
                }
                list++;
                {
                    register uintptr_t offset TERRAIN_REG("$3") = sector * sizeof(*entry);
                    SfTerrSectorEntry *base;
                    uint32_t address;
                    TERRAIN_KEEP(offset);
                    base = gTerrSector;
                    address = block->address;

                    offset += (uintptr_t)base;
                    ((SfTerrSectorEntry *)(uintptr_t)offset)->blocks_04[slot] =
                        (uint32_t *)(uintptr_t)address;
                }
                entries = *(uint32_t *)(resource + 0x34);
                index++;
                if (index >= entries)
                    break;
                cacheOffset += sizeof(CacheBlock);
            } while (1);
        }
        previousIndex = (uint8_t)previous;
        scratch.request.context = previousIndex;
        TerrainStreamCallback(&scratch.request);
        DeactivateSector(previousIndex);
    }
    SysLoadTextureCacheOverlay(0, 0);
}
