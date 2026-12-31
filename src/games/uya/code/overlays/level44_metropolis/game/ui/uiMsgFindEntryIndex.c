// shelf-compile-profile: g8_opt_stack_ps2eeas

typedef struct {
    unsigned char reserved[44];
    int count;
} MessageState;

extern MessageState D_003B61E0;
extern unsigned char *g_uiMsgEntryTable_Metropolis;

int uiMsgFindEntryIndex_Metropolis(int id)
{
    int result = -1;
    int index;

    for (index = 0; index < D_003B61E0.count; ++index) {
        if (*(int *)(g_uiMsgEntryTable_Metropolis + index * 16 + 4) == id) {
            result = index;
            break;
        }
    }
    return result;
}
