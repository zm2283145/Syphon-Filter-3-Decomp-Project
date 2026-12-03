/* Overlay module call stubs: MAIN .rdata 0x8010B824-0x8010BD2C (1,288 bytes).
 * gDispatchFunctions (0x8010F0F0) points at 24-byte stubs, each followed by the name of the
 * DLF.RFF OBJ_*.BNR module it calls ("OBJ_SCAM", ...). A stub is 'lui t0,0x8001; ori t0,t0,0;
 * jalr a1,t0' plus three zero words; the loader patches the address when the module is loaded.
 * The SF2 prototype has the same layout at 0x80102130 (unnamed in SYPHON.MAP; preceded there by
 * the same 32 zero bytes), so all names here are guesses: gStub<module> for the stubs, D_<address>
 * for the anonymous name literals and the leading zero block. The last name ("OBJ_GEN",
 * 0x8010BD2C) is in strings_8010BD2C.c. */

#define RDATA __attribute__((section(".rdata")))

RDATA const unsigned int D_8010B824[8] = { 0, 0, 0, 0, 0, 0, 0, 0 };
RDATA const unsigned int gStubOBJ_SCAM[6] = { 0x3C088001, 0x35080000, 0x01002809, 0, 0, 0 };
RDATA const char D_8010B85C[] = "OBJ_SCAM";
RDATA const unsigned int gStubOBJ_PROP[6] = { 0x3C088001, 0x35080000, 0x01002809, 0, 0, 0 };
RDATA const char D_8010B880[] = "OBJ_PROP";
RDATA const unsigned int gStubOBJ_PARA[6] = { 0x3C088001, 0x35080000, 0x01002809, 0, 0, 0 };
RDATA const char D_8010B8A4[] = "OBJ_PARA";
RDATA const unsigned int gStubOBJ_VEH[6] = { 0x3C088001, 0x35080000, 0x01002809, 0, 0, 0 };
RDATA const char D_8010B8C8[] = "OBJ_VEH";
RDATA const unsigned int gStubOBJ_SWIT[6] = { 0x3C088001, 0x35080000, 0x01002809, 0, 0, 0 };
RDATA const char D_8010B8E8[] = "OBJ_SWIT";
RDATA const unsigned int gStubOBJ_EFX2[6] = { 0x3C088001, 0x35080000, 0x01002809, 0, 0, 0 };
RDATA const char D_8010B90C[] = "OBJ_EFX2";
RDATA const unsigned int gStubOBJ_SNOW[6] = { 0x3C088001, 0x35080000, 0x01002809, 0, 0, 0 };
RDATA const char D_8010B930[] = "OBJ_SNOW";
RDATA const unsigned int gStubOBJ_SNKF[6] = { 0x3C088001, 0x35080000, 0x01002809, 0, 0, 0 };
RDATA const char D_8010B954[] = "OBJ_SNKF";
RDATA const unsigned int gStubOBJ_EFX[6] = { 0x3C088001, 0x35080000, 0x01002809, 0, 0, 0 };
RDATA const char D_8010B978[] = "OBJ_EFX";
RDATA const unsigned int gStubOBJ_EFX4[6] = { 0x3C088001, 0x35080000, 0x01002809, 0, 0, 0 };
RDATA const char D_8010B998[] = "OBJ_EFX4";
RDATA const unsigned int gStubOBJ_RAIN[6] = { 0x3C088001, 0x35080000, 0x01002809, 0, 0, 0 };
RDATA const char D_8010B9BC[] = "OBJ_RAIN";
RDATA const unsigned int gStubOBJ_PATH[6] = { 0x3C088001, 0x35080000, 0x01002809, 0, 0, 0 };
RDATA const char D_8010B9E0[] = "OBJ_PATH";
RDATA const unsigned int gStubOBJ_NVNS[6] = { 0x3C088001, 0x35080000, 0x01002809, 0, 0, 0 };
RDATA const char D_8010BA04[] = "OBJ_NVNS";
RDATA const unsigned int gStubOBJ_NVIS[6] = { 0x3C088001, 0x35080000, 0x01002809, 0, 0, 0 };
RDATA const char D_8010BA28[] = "OBJ_NVIS";
RDATA const unsigned int gStubOBJ_LSPT[6] = { 0x3C088001, 0x35080000, 0x01002809, 0, 0, 0 };
RDATA const char D_8010BA4C[] = "OBJ_LSPT";
RDATA const unsigned int gStubOBJ_LIR[6] = { 0x3C088001, 0x35080000, 0x01002809, 0, 0, 0 };
RDATA const char D_8010BA70[] = "OBJ_LIR";
RDATA const unsigned int gStubOBJ_LDET[6] = { 0x3C088001, 0x35080000, 0x01002809, 0, 0, 0 };
RDATA const char D_8010BA90[] = "OBJ_LDET";
RDATA const unsigned int gStubOBJ_LROT[6] = { 0x3C088001, 0x35080000, 0x01002809, 0, 0, 0 };
RDATA const char D_8010BAB4[] = "OBJ_LROT";
RDATA const unsigned int gStubOBJ_LIT[6] = { 0x3C088001, 0x35080000, 0x01002809, 0, 0, 0 };
RDATA const char D_8010BAD8[] = "OBJ_LIT";
RDATA const unsigned int gStubOBJ_IMAG[6] = { 0x3C088001, 0x35080000, 0x01002809, 0, 0, 0 };
RDATA const char D_8010BAF8[] = "OBJ_IMAG";
RDATA const unsigned int gStubOBJ_HELI[6] = { 0x3C088001, 0x35080000, 0x01002809, 0, 0, 0 };
RDATA const char D_8010BB1C[] = "OBJ_HELI";
RDATA const unsigned int gStubOBJ_GLSS[6] = { 0x3C088001, 0x35080000, 0x01002809, 0, 0, 0 };
RDATA const char D_8010BB40[] = "OBJ_GLSS";
RDATA const unsigned int gStubOBJ_EFX3[6] = { 0x3C088001, 0x35080000, 0x01002809, 0, 0, 0 };
RDATA const char D_8010BB64[] = "OBJ_EFX3";
RDATA const unsigned int gStubOBJ_FIRE[6] = { 0x3C088001, 0x35080000, 0x01002809, 0, 0, 0 };
RDATA const char D_8010BB88[] = "OBJ_FIRE";
RDATA const unsigned int gStubOBJ_ROT[6] = { 0x3C088001, 0x35080000, 0x01002809, 0, 0, 0 };
RDATA const char D_8010BBAC[] = "OBJ_ROT";
RDATA const unsigned int gStubOBJ_FNPC[6] = { 0x3C088001, 0x35080000, 0x01002809, 0, 0, 0 };
RDATA const char D_8010BBCC[] = "OBJ_FNPC";
RDATA const unsigned int gStubOBJ_ELEV[6] = { 0x3C088001, 0x35080000, 0x01002809, 0, 0, 0 };
RDATA const char D_8010BBF0[] = "OBJ_ELEV";
RDATA const unsigned int gStubOBJ_TGT[6] = { 0x3C088001, 0x35080000, 0x01002809, 0, 0, 0 };
RDATA const char D_8010BC14[] = "OBJ_TGT";
RDATA const unsigned int gStubOBJ_ELEF[6] = { 0x3C088001, 0x35080000, 0x01002809, 0, 0, 0 };
RDATA const char D_8010BC34[] = "OBJ_ELEF";
RDATA const unsigned int gStubOBJ_DORP[6] = { 0x3C088001, 0x35080000, 0x01002809, 0, 0, 0 };
RDATA const char D_8010BC58[] = "OBJ_DORP";
RDATA const unsigned int gStubOBJ_DOOR[6] = { 0x3C088001, 0x35080000, 0x01002809, 0, 0, 0 };
RDATA const char D_8010BC7C[] = "OBJ_DOOR";
RDATA const unsigned int gStubOBJ_INTR[6] = { 0x3C088001, 0x35080000, 0x01002809, 0, 0, 0 };
RDATA const char D_8010BCA0[] = "OBJ_INTR";
RDATA const unsigned int gStubOBJ_BEAM[6] = { 0x3C088001, 0x35080000, 0x01002809, 0, 0, 0 };
RDATA const char D_8010BCC4[] = "OBJ_BEAM";
RDATA const unsigned int gStubOBJ_PART[6] = { 0x3C088001, 0x35080000, 0x01002809, 0, 0, 0 };
RDATA const char D_8010BCE8[] = "OBJ_PART";
RDATA const unsigned int gStubOBJ_SND[6] = { 0x3C088001, 0x35080000, 0x01002809, 0, 0, 0 };
RDATA const char D_8010BD0C[] = "OBJ_SND";
RDATA const unsigned int gStubOBJ_GEN[6] = { 0x3C088001, 0x35080000, 0x01002809, 0, 0, 0 };
