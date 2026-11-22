# xgameruntime — unofficial Guilty Gear -Strive- fork

> **Unofficial, personal fork of [xodus-gaming/xgameruntime](https://github.com/xodus-gaming/xgameruntime). Not affiliated with or endorsed by the Xodus team.**
> **The changes were written with an AI assistant (Claude).** Upstream does not accept AI-generated code, so none of this is proposed there.

This fork implements in C++ every xgameruntime module that Guilty Gear -Strive- (Microsoft Store) needs to run on Linux,
online included. It is meant to be used with the companion Xodus fork:
[xodus-strive-fork](https://github.com/08006661920/xodus-strive-fork), whose `strive.sh` builds the launch setup.

Build as upstream does (`cmake --preset win64 && cmake --build build/windows-x64`, cross-compiled with `win64-target.cmake`);
the result is `build/windows-x64/bin/xgameruntime.dll`.

License: LGPL-2.1, same as upstream (see `LICENSE`).
