/* Keep the original hook labels. The native slots select path updates,
 * restoration and player-triggered evasion. */
#ifdef SF_PS1_MATCHING
#define jungle3BossAction SF3FOG_Jungle3FirstHook
#define jungle3BossPathPoint SF3FOG_Jungle3SetFlagIfZero
#define jungle3BossDamage SF3FOG_Jungle3GatedVectorCall
#define jungle3BossID sf3_fog_jungle3_first_object
#define mJungle3BayDoorID sf3_fog_jungle3_second_object
#define jungleCurrentPlayerMode sf3_fog_jungle3_gate
#define jungleReactToPosition sf3_fog_jungle3_vector_call
#define jungleObjectTable InitGlobal_80121BFC
#endif

typedef struct {
    uint8_t reserved[42];
    uint8_t category;
    uint8_t reserved2[31];
    int16_t subtype;
} JungleObjectRecord;
