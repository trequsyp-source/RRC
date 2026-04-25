# Changelog

All notable changes to Rust Recoil Control will be documented in this file.

## [Unreleased]

### Fixed
- **Critical bugs:**
  - Removed duplicate `<vector>` include and added `<atomic>` header
  - Converted shared global variables (`CurrentWeapon`, `CurrentScope`, `ModSILEN`, `ScriptEnabled`) to `std::atomic` for thread safety
  - Fixed persistent state mutation in `BarrelData()` — no longer modifies global `BarrelSILEN`
  - Changed process priority from `REALTIME_PRIORITY_CLASS` to `HIGH_PRIORITY_CLASS` to prevent system lockup
- **Medium priority:**
  - Fixed signed/unsigned comparison bugs in `GetCoordinate()` and `DelayingMulti()` with explicit casts
  - Fixed `BulletCheck()` underflow on empty vector by adding `!coords->empty()` guard
  - Raised Sensitivity slider lower bound from `0.001` to `0.05` to prevent extreme mouse movements
  - Added proper worker thread shutdown with `g_WorkerRunning` flag and `WaitForSingleObject` join
- **Low priority:**
  - Improved `ResetDevice()` error handling — removed crash on failure, always recreates device objects
  - Cleaned up dead `t_` variable in `SlowRec()` and added `steps <= 0` guard

### Changed
- **Theme:** Applied One Dark (VS Code) color scheme
  - Background `#282A34`, accent `#61AFEF`, orange `#E0905F`, purple `#BC8FDB`, green `#98C379`, red `#E06C75`
  - Consistent 4px rounding, 1px border, refined spacing
- **UI Layout:**
  - 3-column weapon grid (more compact)
  - Color-coded section headers matching One Dark syntax colors
  - Transparent title bar minimize/close buttons (hover to reveal)
  - Color-coded status line: `Weapon: AK-47  Scope: 8x  Barrel: Silencer`
  - Replaced solid status button with semi-transparent tinted backgrounds
- **Icon:**
  - Generated new One Dark-themed icon (reticle design with recoil vector arrow)
  - Multi-resolution ICO (16, 24, 32, 48, 64, 128, 256 px)
  - Added `resource.rc`, `resource.h`, `icon.ico` to Visual Studio project
  - Set both `ICON_BIG` and `ICON_SMALL` for title bar + taskbar display
- **RGB Border:**
  - Added animated RGB loop border around window
  - Smooth HSV→RGB conversion, 0.5° hue increment per frame (~12s full cycle)
- **Per-Weapon Timing:**
  - Refactored `WeaponBase` to unified `WeaponTiming` struct with `WaitTime`, `RPM`, `Name`
  - Corrected all weapon timings to match Rust's actual rate-of-fire:
    - AK-47: `133.33ms` → `129.63ms` (462.857 RPM)
    - LR-300: `120ms` (500 RPM) ✓
    - MP5: `89ms` → `85.71ms` (700 RPM)
    - SMG: `90ms` → `75.00ms` (800 RPM)
    - Thompson: `113ms` → `150.00ms` (400 RPM)
  - Added runtime tuning controls:
    - `TimingScale` slider (0.80×–1.20×) — multiplier on base delay
    - `TimingOffset` slider (-20 to +20 ms) — constant delay offset
    - Live RPM readout showing both base and effective values
    - `Reset Timing` button and integration into `Reset All`
  - Preserved AK's per-bullet micro-pattern by treating `MTimeAK` entries as ratios of the original 133.33ms reference, so tuning the base value maintains the relative bullet-to-bullet timing

### Technical
- Replaced deprecated `mouse_event` with `SendInput` (from earlier session)
- Refactored boolean flags to enums (`WeaponType`, `ScopeType`)
- Centralized recoil calculations in helper functions
