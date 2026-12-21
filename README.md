# Fast Layouts
This is where she makes a mod.

<img src="logo.png" width="150" alt="the mod's logo" />

*Update logo.png to change your mod's icon (please)*

## Getting started
We recommend heading over to [the getting started section on our docs](https://docs.geode-sdk.org/getting-started/) for useful info on what to do next.

## Build instructions
For more info, see [our docs](https://docs.geode-sdk.org/getting-started/create-mod#build)
```sh
# Assuming you have the Geode CLI set up already
geode build
```

# API
This mod comes with an API that can be used to disable use of this mod.
The API is as follows:
```cpp
#include <metrose.fast-layouts/API.hpp>

$on_mod(Loaded){
    // to enable the anticheat, register your mod
    fl::cheats::registerMod();
    
    // to disable the anticheat, unregister your mod and it will be disabled when there are no registered mods
    fl::cheats::unregisterMod();
    
    // you can also check if your mod is currently registered
    if(fl::cheats::isModRegistered())
        // oh look it is!
}
```

# Resources
* [Geode SDK Documentation](https://docs.geode-sdk.org/)
* [Geode SDK Source Code](https://github.com/geode-sdk/geode/)
* [Geode CLI](https://github.com/geode-sdk/cli)
* [Bindings](https://github.com/geode-sdk/bindings/)
* [Dev Tools](https://github.com/geode-sdk/DevTools)
