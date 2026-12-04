/* MAIN .sdata 0x80121938-0x80121A2C (244 bytes): small initialized globals addressed through gp.
 * Object starts are the addresses MAIN/overlay code loads or stores (gp-relative or lui/lo
 * pairs) plus symbols the matched SF3 code names; every object extends to the next start
 * (.sdata objects are at most 8 bytes with -G8, so longer runs are split into words).
 * Names: from matched SF3 code where it names the address, otherwise D_<address>. */

extern char D_80123364[];

unsigned short _gp = 0x0000;
unsigned short D_8012193A = 0x0000;
unsigned int D_8012193C = 0xFFFFFFFF;
unsigned int D_80121940 = 0x00000000;
unsigned short gCameraID = 0x0000;
unsigned short D_80121946 = 0x0000;
unsigned int D_80121948 = 0x00000000;
unsigned int D_8012194C = 0x00000000;
unsigned int D_80121950 = 0x00000000;
unsigned int D_80121954 = 0x00000000;
unsigned int gTerrainFog = 0x000107FF;
unsigned char D_8012195C = 0x00;
unsigned char gSplitVertical = 0x01;
unsigned short D_8012195E = 0x0000;
unsigned short D_80121960 = 0x0001;
unsigned short D_80121962 = 0x0000;
unsigned int D_80121964 = 0x00000000;
unsigned int D_80121968 = 0x00000000;
unsigned char D_8012196C = 0x01;
unsigned char D_8012196D = 0x00;
unsigned short D_8012196E = 0x0000;
unsigned int gFlashEffect = 0x00000000;
unsigned int sf3_registered_level_word = 0xFFFFFFFF;
unsigned int sf3_point_source_head = 0x00000000;
unsigned int D_8012197C[2] = { 0x00000000, 0x00000000 };
unsigned int D_80121984 = 0x00000003;
unsigned int D_80121988[2] = { 0x00000000, 0x00000000 };
unsigned int D_80121990[2] = { 0x00000000, 0x00000000 };
unsigned int D_80121998 = 0x00000000;
unsigned int D_8012199C = 0x00000000;
unsigned int D_801219A0 = 0x00000000;
unsigned int sf3_packet_area_word0 = 0x00000000;
unsigned int sf3_packet_area_word1 = 0x00000000;
unsigned int menuFlag_801219AC = 0x00000000;
unsigned int D_801219B0 = 0x00000000;
unsigned int D_801219B4 = 0x00000000;
unsigned int gCollideXZ = 0x00000130;
unsigned int gCollideY = 0x00000188;
unsigned int gFineCollideXZ = 0x000000A5;
unsigned int D_801219C4 = 0x00000000;
unsigned int D_801219C8[2] = { 0x00000000, (unsigned int)D_80123364 };
unsigned int D_801219D0 = 0x00000000;
unsigned int D_801219D4 = 0x00000000;
unsigned int gDamagePolyPtr = 0x00000000;
unsigned int D_801219DC = 0x00000000;
unsigned short initObjectCount_801219E0 = 0x00C8;
unsigned short initObjectIndex_801219E2 = 0xFFFF;
unsigned int D_801219E4 = 0x000000AD;
char D_801219E8[8] = "GPU ERR";
unsigned int D_801219F0 = 0x00000001;
unsigned int sf_ir_light_color_8011ed20 = 0x00001E00;
char D_801219F8[8] = "SDPKFL";
unsigned int D_80121A00 = 0x00000001;
unsigned int D_80121A04 = 0x00000000;
unsigned int D_80121A08 = 0x00000000;
unsigned int D_80121A0C = 0x00000000;
unsigned int D_80121A10 = 0x00000000;
unsigned int D_80121A14[2] = { 0x00500070, 0x005000A0 };
unsigned int D_80121A1C = 0x00000000;
unsigned int D_80121A20 = 0x00000000;
unsigned int D_80121A24 = 0x00000000;
unsigned int D_80121A28 = 0x00000001;
