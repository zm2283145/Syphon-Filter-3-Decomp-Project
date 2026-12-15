/* Keep the original hook labels. The native slots select path updates,
 * restoration and player-triggered evasion. */
#define JungleUpdateTemporaryPath SF3FOG_Jungle3FirstHook
#define JungleRequestPathRestore SF3FOG_Jungle3SetFlagIfZero
#define JungleReactToPlayer SF3FOG_Jungle3GatedVectorCall

#ifdef SF_PS1_MATCHING
#define jungleTrackedId sf3_fog_jungle3_first_object
#define jungleThreatId sf3_fog_jungle3_second_object
#define jungleRestoreRequested sf3_fog_jungle3_flag
#define jungleHookTimer sf3_fog_jungle3_event_flag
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
