# Retail MENU pending-state function

The published SF2 source for `MenuSetPendingStateIfActive` supplies a natural
C form. The complete SF3 USA retail `BIN/MENU.OVL` body is uniquely located
at file offset `[0x51AC, 0x51D0)` and is 36 bytes. Its fixed instructions
preserve the conditional test, constant 10, branch target, and return;
only the LUI/LW/SW fields for game data differ from SF2.

The SF3 body loads its active word from `0x801223F4` and conditionally stores
10 to `0x8014F9E4`. These addresses were decoded from the retail instructions;
the C identifiers and word types are authored minimum views. The independent
CDK build matches the complete 36-byte body, SHA-256
`15da1c17edcb748929ae8cb8c4a307767bb190e16297035d3ae83205e85eaa67`.
The retail `MENU.OVL` file SHA-256 is
`59c51285dd19a05aa4c69b41f9f7bceb6c90128726be2dac40437fdb2b4c8f97`.
No runtime overlay load address is claimed by the nominal linker anchor.

```powershell
python tools/match_menu_pending.py --verify --analysis-root D:\Claude\SF3\analysis
```
