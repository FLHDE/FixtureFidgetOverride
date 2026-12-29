# FixtureFidgetOverride
Allows the fidget script of any `GfNpc` to be overwritten in Single Player only.
This is principally useful for mods that provide custom fidget scripts while aiming to be compatible with vanilla clients when hosting a server.
[Freelancer: HD Edition](https://github.com/FLHDE/freelancer-hd-edition) for instance is based on JFLP which gives all robot traders a custom fidget script to resolve Spew warnings.
However, JFLP servers instruct vanilla clients to load a fidget script which they do not have, thus causing them to crash (see https://github.com/FLHDE/freelancer-hd-edition/issues/266). Mods could stick to the vanilla fidget scripts in `mbases.ini` but use FixtureFidgetOverride to ensure all robot traders have the custom fidget scripts in Single Player.
This prevents Spew warnings in Single Player while not causing vanilla clients to crash when hosting servers.

## Installation instructions
Copy `FixtureFidgetOverride.dll` to the `DLLS/BIN` folder of your Freelancer installation. Next, open `freelancer.ini` and append `FixtureFidgetOverride.dll` to the `[Initial SP DLLs]` section.

In the `EXE` folder, create a new file called `FixtureFidgetOverride.ini`. Create a header with any name and below it add lines of two values each with any key. The first value should be the nickname of the `GfNpc` that should have its fidget script overwritten, and the second value the path of the new fidget script. For example:

```ini
[FixtureFidgetOverrides]
override = li0202_fix_trader, scripts\vendors\robot_commtrader_fidget.thn
override = br0204_fix_trader, scripts\vendors\robot_commtrader_fidget.thn
```

## Build instructions
Build the project using the `NMAKE` tool from Visual C++ 6.0. This will output the `FixtureFidgetOverride.dll` file in the project's root folder. Building the project using other compilers may require the code to be modified.
