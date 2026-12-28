# RC1 racing car software

Sample source code for the **Racing Car** repository of ReSpecT. The car, its
team and its defects are invented. The code is a teaching example: it has never
controlled a real vehicle and must not be used in one.

| Folder | Control unit | What it does |
|---|---|---|
| `vehicle_control_unit` | Vehicle control unit | Drive state, pedal sensors, regeneration, pit limiter, energy prediction |
| `inverter` | Inverter | Watches the torque request, compares measured and requested torque |
| `battery_controller` | Battery controller | Watches cell voltage and temperature |
| `display` | Steering wheel display | Replaces old values by dashes |
| `lights` | Rain light | Finds a broken LED string |
| `common` | All | Units and fault classes |

## Item IDs

Seven-character IDs such as `N3WPMWI` are items in ReSpecT. A source file names
the requirement it implements, a test names its unit test item, and a commit
message names the task, defect or change request it belongs to.

## Build and test

```
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

It needs CMake 3.20 and a C11 compiler, nothing else.

## Licence

MIT, see `LICENSE`.
