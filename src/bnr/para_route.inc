/* Indexed paths have a count and a separate point array. Linked paths
 * store the next index in each point, with -1 marking the end. */
enum { PARA_ROUTE_INDEXED = 1, PARA_ROUTE_LINKED = 2 };

typedef struct {
    int16_t v[3];
    int16_t pad;
} ParaPoint8;

typedef struct {
    int16_t v[3];
    int16_t flags;
    int8_t next;
    uint8_t pad[3];
} ParaPoint12;

typedef struct {
    int32_t count;
    const ParaPoint8 *points;
} ParaPath8;
