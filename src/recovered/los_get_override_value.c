/* LOSGetOverrideValue: name is a GUESS (SF3 routine reading the value LOSOverride stores in mLosOverride[3]). */
extern int mLosOverride[];

int LOSGetOverrideValue(void)
{
    return mLosOverride[3];
}

