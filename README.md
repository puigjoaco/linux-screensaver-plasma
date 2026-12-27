# Plasma Visual Screensaver

A native Qt 6 / KDE Frameworks 6 visual screensaver for KDE Plasma on Wayland.
It starts after a configurable idle interval, covers every connected output,
and disappears on the first keyboard, pointer, touch, or compositor resume
event.

## Install on Kubuntu 26.04

Download the `.deb` and its `.sha256` file from the
[latest GitHub Release](https://github.com/StantonMatt/plasma-wayland-screensaver/releases/latest).
In the download directory, verify and install it with:

```bash
sha256sum --check plasma-visual-screensaver_*.deb.sha256
sudo apt install ./plasma-visual-screensaver_*.deb
```

You can also double-click the `.deb` to install it with Discover. The package
adds the application launcher and KDE autostart integration. It starts in the
background at the next Plasma login; to start it immediately, run:

```bash
plasma-visual-screensaver --background
```

Open **Plasma Visual Screensaver** from the application menu to configure it.
Changes apply immediately, and each page's **Defaults** button can be undone.
Settings are retained across upgrades in
`~/.config/plasma-visual-screensaverrc`.
The **About** page shows the installed application version. Its
**Check for Updates** button opens KDE Discover's system update page, where PPA
updates can be reviewed and installed. If Discover is unavailable, the button
opens the latest GitHub release instead.

> **Security notice:** this is a decorative overlay on an **unlocked** session.
> It does not authenticate, lock input, protect running applications, or replace
> Plasma's lock screen. Anyone who dismisses it can use the session.

## Visual polish 0.30.0

Visuals are no longer held back by photosensitivity limits. Flashes,
lightning and impacts can now be brighter and faster.

Digital Rain lightning strikes as a branching bolt with a cool blue-white
glow and restrikes, and the rain glints in the flash. Bouncing Balls light
up on every impact and drift sideways more naturally instead of hopping in
place. Kaleidoscope twists sooner and more briskly, pours its glass out
gradually and refills sooner.

Ribbons gusts are livelier without emptying the screen, heads glow warm
right to the tip and Maelstrom rings glow hot while keeping their colour.
Fireflies flash more freely at high Speed, with less rigid group timing.
Constellation figures fade smoothly when a star dies, and nearby stars no
longer dim when a comet or nova passes.

## Visual polish 0.29.0

Aurora Drift has smoother curtain detail, gentler storm growth and more
consistent colour through long sessions. Digital Rain keeps bright heads
near the floor, gives Pastel glyphs richer colour and draws round Braille
dots. Bouncing Balls bounce longer, with
narrower heavy trails and steadier pacing across monitors. Kaleidoscope has
smoother glass motion and chamber turns, clearer shadows and lower simulation
cost.

Ribbons gives Pastel strands richer colour on black, scatters its silver
motes more loosely and lets Gust lanes curve. Maelstrom rings are less
regular, faint far strands draw fewer tight loops and long strands no
longer whip. At high Speed, Gust and Maelstrom move more calmly, and Ember
glows warmer.

## Aurora Drift 0.28.0

Aurora Drift shows folded curtains over a starry northern horizon. Storms
brighten the sky, send a wave across connected screens and fade into softly
pulsing patches. Choose a forest, mountains or open sky, adjust solar activity
and switch stars or rare sky events on and off. The old Aurora look has
changed on purpose. Reduced motion holds a still sky and gently renews it
about every ten minutes.

## Ribbons 0.28.0

Ribbons follows a school of silk strands through a changing current. They
twist, braid, fray and grow as gusts and whirlpools pass through. Spanning
carries one current across every monitor. The old Ribbons look has changed
on purpose. Reduced motion holds a composition for ten minutes, then gently
dissolves into a new one.

## Kaleidoscope 0.27.0

Kaleidoscope looks into a chamber of moving coloured glass. Shards, beads and
silver motes tumble behind repeating mirrors, with Mandala and Lattice folds.
A slow hand turns the chamber, pours out the glass and brings in a new batch.
Spanning carries one chamber across every monitor; reduced motion holds a
still arrangement.

## Digital Rain 0.27.0

Matrix becomes Digital Rain: a field of glyphs with depth, changing weather
and bright falling heads. Choose alphabets, Drizzle or Steady rain, and let
gusts, strikes and clearings pass through. Spanning shares one rain field
across every monitor. The old Matrix look has changed on purpose; reduced
motion shows a still photograph that renews gently every five minutes.

## Bouncing Balls 0.27.0

Bouncing Balls fills a room with rubber, glass and metal balls. They roll,
spin, trade momentum and wake into charged hops, leaving soft light trails.
Tilts and Zero-G change the room, and Spanning lets balls cross the shared
terrain of every monitor. The old Bounce look and motion have changed on
purpose. Reduced motion holds a balanced still life.

## Floating Orbs 0.26.0

Floating Orbs moves like a colony in a slow current. Neighbouring orbs form
rafts, fuse or swallow smaller orbs. Large orbs split, old ones release motes,
and new orbs grow from what they leave behind. Choose soft Glow, polished
Glass or iridescent Bubbles, and Drift, Rise or Swirl currents. World events
gather dandelions, processions and foam. The moving clock parts the flow,
and Spanning carries one colony across every monitor.

## Starfield 0.26.0

Starfield takes a voyage through a living galaxy. Stars gather in clusters,
nebulae glow around hot neighbours, and the ship steers towards new sights.
Cruise gives way to warp, then slows for the next arrival. Comets and other
passing lights cross the view. In Spanning mode one voyage crosses every
monitor. Reduced motion parks the view at a star cluster.

## Fireflies 0.26.0

Fireflies fills a living meadow as dusk deepens into night. Lights answer
each other, court and land, while hunters, gusts and showers change the
scene. Sometimes the meadow gathers into a glowing tree. Choose grass or a
forest horizon, tune Synchrony and Light trails, or hold a still exposure
with reduced motion. Spanning shares one night across every monitor.

## Constellation 0.25.0

Constellation is a living night sky. Stars are born in nurseries, drift on
slow currents and pull together under gravity. They form star-chart figures
that trace in, hold, and dissolve when a star dies or wanders off. Giants end
as supernovae that leave a glowing remnant. Shooting stars, satellites, comets
and meteor showers pass by, and now and then the sky gathers or goes still.
In Spanning mode one sky crosses every monitor.

## Slithering Snakes 0.21.0

Trapped snakes now fight their way out with what they hold. When a snake is
boxed in, it checks each stored power-up as an escape: Venom bites through
the blocking body, Phase slips through it, Frost freezes the snakes closing
in, Surge outruns a closing gap and Flip reverses out. It spends the
cheapest item that gets it out alive and keeps its items when a free path
exists.

## Architecture

- `IdleMonitor` registers a `KIdleTime` timeout ten seconds before the
  configured interval, because PowerDevil enforces a new inhibition after five
  seconds and may turn the display off after the same interval. It arms
  `catchNextResumeEvent()` while the visual is active. It does not read or poll
  `/dev/input`.
- `ScreensaverStateMachine` owns the waiting/activating/active transitions and
  is independently unit tested.
- `OverlayManager` creates one `QQuickView` per `QScreen`. Each view is a
  LayerShellQt overlay-layer surface anchored to all four edges of its assigned
  output. Qt screen add/remove and geometry signals handle hot-plug, resizing,
  rotation, and rearrangement. Optional exclusive zone `-1` coverage extends
  surfaces beneath Plasma panels without changing panel configuration.
- `HangGuard` covers the overlays' worst case: they hide every output and take
  the keyboard, so a frozen process would lock the user out. While they are on
  screen, a kernel timer kills the process after 20 seconds without a response
  from its main thread, and KWin removes the windows. A systemd drop-in for the
  autostart unit then starts the service again.
- `Inhibitor` requests the XDG Desktop Portal `Inhibit` API with both idle and
  suspend flags. If the portal fails it requires `org.freedesktop.ScreenSaver.Inhibit`
  for idle/display/locking inhibition and also attempts
  `org.freedesktop.PowerManagement.Inhibit` for suspend inhibition. Activation is
  refused if ScreenSaver inhibition fails; any suspend cookie is then released.
  Before an idle activation it also asks PowerDevil whether another application
  is keeping the display awake, such as a video call, presentation or remote
  session. If so, the screensaver waits for another complete idle interval.
  Previews are never postponed.
- `ApplicationController` ties those components together and exports
  single-instance D-Bus commands for settings, preview, and quit.
- Animation and background are independent. Replaceable animation modules
  provide None, Aurora Drift, Floating Orbs, Bouncing Balls, Hyperspace,
  Digital Rain, Kaleidoscope, Fireflies, Neon Ribbons, Constellations, and
  Slithering Snakes (with adjustable Intelligence and Aggression, the latter
  defaulting to 100%; AI plans paths, avoids collisions, and seeks open space,
  with far fewer aimless escape loops; bigger snakes contest food and cut rivals
  off, while smaller snakes avoid losing head-on encounters; short boosts for cut-offs,
  escapes and food races cost tail segments dropped as edible pellets and
  need time to cool down; snakes avoid walls more reliably. Glowing hexagon
  power-ups grant one effect at a
  time: Surge gives free, back-to-back boosts and a faster snake for chained
  attacks, Magnet pulls in food from three times as far, and Phase lets snakes
  slip through rivals' bodies until it wears off. Snakes store up to three
  power-ups as gems on their neck and use them when it matters: Phase to
  escape traps, Surge to win races and cut-offs, Frost when rivals bunch up,
  Venom to bite, and Magnet near food. Stored items expire after a minute
  and drop on death. The “Snakes save power-ups for later” setting is on by
  default. Snakes seek power-ups out to hunt,
  scavenge and escape. Bolder, smarter snakes race hard for power-ups and
  contested food, boost to cut rivals off, and use power-ups offensively. They
  guard the next capsule and hold short grudges. A one-second landing
  signal and contest arcs show the race. Surge has a yellow bow wave,
  slipstream ribbons and contrail; Magnet has an orbiting ring and Phase a
  translucent hologram. Prism seeds show a
  three-second ripening timer; snakes circle them and race to pounce when ripe.
  The winner gulps a rainbow meal, with a bulge travelling down its body.
  Venom capsule holders hunt rivals and bite their bodies to sever their tails.
  Severed tails thrash, then shatter into food. An acid spine, fangs and a strike
  pose show who holds Venom. Bitten snakes face the attacker and hold a grudge.
  Frost capsules send out a Nova: rivals turn icy, crawl and turn slowly for
  2.5 seconds while hunters plan cut-offs. Survivors shed ice and briefly
  resist another freeze. Calm keeps the crystals and suppresses shiver and breath.
  Starfall announces a feeding zone, then showers it with meteors that become
  stars. Snakes race into the disk to feed and contest the shower. Nightfall
  dims their bodies while eyes glow, idle snakes doze and hunters keep prowling.
  Toggle these set pieces with the World events checkbox.
  Turn power-ups off with the Settings checkbox;
  glossy, shaded, glowing bodies with pointed tails,
  chevrons, saddle bands and glowing spine lights on the biggest snakes;
  spade-shaped heads with nine moods, expressive faces, rare emote bubbles,
  eyes that follow movement, blinking and tongue flicks; a gold crown for the
  leader, boost bow waves and contrails, sparks
  on kills, bodies that dissolve into shards, and new food sprites; visibly
  magnetic food, collision-safe spawning, exact head-path body following,
  outward self-tail escapes, swept neck/body collision detection that follows
  the tapered body, forward growth, persistent food vacuum locks, optional
  self-collision, deadly or wraparound edges, and
  size-proportional edible death particles). Simulation and rendering
  optimisations keep CPU use at or below 0.13.0 in long sessions. Systems without
  shader support keep the previous look automatically. A soft
  shadow keeps the clock readable over busy scenes. Snakes can grow without a
  length cap, up to filling a monitor, while giants keep moving at a sensible
  speed. Enable "Limit snake length" to apply adaptive individual and arena-wide
  painted-area budgets; it is off by default. Extreme late-game growth requires
  progressively more food. Ambient food expires after a randomized 34–46 seconds
  and is replenished elsewhere
  to avoid persistent bright points on OLED panels;
  backgrounds provide Pure Black and several dark gradients. Every module has
  contextual controls for motion speed, population/detail, scale, palette, and
  trails or glow. Snakes options are grouped under Rules, and previously
  hard-to-read grey settings text is readable in dark themes. Frame-rate choices
  range from 15 through 240 fps, with an automatic mode that follows each
  output's presentation rate independently.
  Every module also honors the static reduced-motion setting.
- `PresentationClock` gives each overlay window its own frame cadence. It uses
  swap feedback to align `QWindow::requestUpdate()` with the output's refresh
  cycle, keeping an absolute pacing grid to avoid drift. If swap feedback is
  unavailable, it falls back to absolute `QChronoTimer` deadlines. Motion
  advances from measured elapsed time rather than assuming an ideal interval.
  This avoids Qt Quick's approximately 60 Hz global animation timer fallback
  when multiple windows are visible, while fixed caps still reduce GPU use.
- Digital Rain builds each glyph stream once as cached Qt Quick text and only
  changes column transforms per frame. It avoids repainting thousands of glyphs
  through JavaScript Canvas on every update.
- Slithering Snakes runs simulation and AI in the Rust core, owned by a native
  `SnakeSimulation`. Physics advances at 30 Hz from the presentation clock,
  with interpolated rendering capped at 60 Hz. Synchronized and seamless modes
  share one world that survives individual monitor removal. Each renderer reads
  the same exported ABI frame directly, with reusable frame and geometry buffers,
  continuous joined body ribbons, food halos, magnetic streaks, eyes, crowns,
  and wrap copies. `Snakes.qml` only binds the native scene-graph item; there is
  no JavaScript simulation or Canvas fallback. Reduced motion pauses the world.
- `AnimationState` advances seamless moving objects once per frame and collides
  them against the union of the actual `QScreen` geometries. Different output
  sizes, vertical offsets, and gaps therefore form real boundaries while an
  object can still cross a physically connected monitor seam. Bouncing Balls
  supports 1–20 independently sized bodies, bidirectional gravity, physics
  speed, elasticity, trails, and optional ball-to-ball collisions.
- `KConfig` stores settings in
  `~/.config/plasma-visual-screensaverrc` (or the configured XDG equivalent).

No X11-only XScreenSaver interfaces are used. The application intentionally
does not modify Plasma's lock, DPMS, suspend, or security configuration.

## Dependencies on Kubuntu 26.04 LTS

The Resolute package catalog available during development contained Qt 6.10.2,
KDE Frameworks 6.24, and LayerShellQt 6.6.4. Install the build dependencies:

```bash
sudo apt update
sudo apt install build-essential cargo rustc cmake ninja-build extra-cmake-modules \
  appstream desktop-file-utils lintian shellcheck \
  qt6-base-dev qt6-base-private-dev qt6-declarative-dev qt6-shadertools-dev qt6-tools-dev \
  libkf6config-dev libkf6idletime-dev liblayershellqtinterface-dev \
  qml6-module-qtquick qml6-module-qtquick-controls qml6-module-qtquick-layouts \
  qml6-module-org-kde-kirigami qml6-module-org-kde-kcmutils \
  qml6-module-org-kde-kirigamiaddons-delegates qml6-module-qtquick-shapes
```

Rust 1.93 or newer is required. CMake prefers `/usr/bin/cargo` and
`/usr/bin/rustc`; Cargo builds use the committed lockfile offline, with no
third-party crates. Debug uses the Rust dev profile; all other build types,
including Debian's `None`, use the optimized release profile.

At runtime Plasma should provide `xdg-desktop-portal`,
`xdg-desktop-portal-kde`, PowerDevil, and the Qt Quick/Controls, Kirigami, KCMUtils, Kirigami Addons delegates,
and Qt Quick Shapes modules. A normal
Kubuntu Plasma installation already includes these.

## Build and run

```bash
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build
ctest --test-dir build --output-on-failure
./build/bin/plasma-visual-screensaver --settings
```

Useful commands:

```bash
./build/bin/plasma-visual-screensaver --preview
./build/bin/plasma-visual-screensaver --background
./build/bin/plasma-visual-screensaver --quit
```

Only one instance runs per session. Subsequent commands are forwarded over the
session D-Bus. Preview saves any pending settings change and then uses the same overlay and
inhibition path as idle activation.

### Snake path developer preview

Stop any installed/background instance, then launch the development build with
the preview-only diagnostics enabled:

```bash
plasma-visual-screensaver --quit
./build/bin/plasma-visual-screensaver --preview --dev
```

For Slithering Snakes, the bright white arrow shows each snake's immediate
steering direction. The current Rust ABI does not export food routes or planned
trajectories. Input dismisses the preview as usual. Developer tracing is never
enabled for automatic idle activation and adds no rendering work to the normal
screensaver.

## Install from source

System-wide installation (including the application launcher and KDE autostart
entry):

```bash
sudo cmake --install build
```

For a user-local install, configure an explicit prefix and ensure its `bin`
directory is on `PATH` when Plasma processes autostart entries:

```bash
cmake -S . -B build-user -G Ninja \
  -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_INSTALL_PREFIX="$HOME/.local" \
  -DKDE_INSTALL_AUTOSTARTDIR="$HOME/.config/autostart" \
  -DKDE_INSTALL_SYSTEMDUSERUNITDIR="$HOME/.local/share/systemd/user"
cmake --build build-user
cmake --install build-user
```

To uninstall, use the install manifest generated for the same build tree:

```bash
sudo xargs -d '\n' rm -v < build/install_manifest.txt
```

Omit `sudo` when uninstalling a user-local build. The explicit destinations in
the user-local configuration are important: XDG reads per-user autostart entries
from `~/.config/autostart`, not `~/.local/etc/xdg/autostart`, and systemd reads
per-user units from `~/.local/share/systemd/user`, not `~/.local/lib/systemd/user`.

The settings file is deliberately not removed. It can be deleted separately:

```bash
rm ~/.config/plasma-visual-screensaverrc
```

Log out and back in after installing to exercise the autostart entry, or launch
`plasma-visual-screensaver --background` immediately.

## Build the distributable package

The release helper performs a clean build, tests, shell and QML lint,
AppStream and desktop-file validation, Debian packaging, Debian policy lint,
package inspection, and checksum generation:

```bash
./scripts/build-deb.sh
```

Artifacts are written to `dist/`. Install the generated package with:

```bash
sudo apt install ./dist/plasma-visual-screensaver_*.deb
```

GitHub Actions runs this process on pushes to `main`, pull requests, and manual
dispatches. The release workflow also builds on pull requests without publishing.
A `v*` tag matching the CMake project version publishes the verified `.deb` and
checksum as GitHub Release assets. See [PUBLISHING.md](PUBLISHING.md) for the
complete maintainer checklist.

## Updating and uninstalling the package

Download a newer release and install it with the same `apt install ./file.deb`
command. Your personal configuration is not part of the package and remains
unchanged.

For automatic updates through Discover, Software Updater, and `apt upgrade`,
use the project's
[Launchpad PPA](https://launchpad.net/~stantonmatt/+archive/ubuntu/plasma-visual-screensaver).
Once its package page reports the Resolute build as **Published**, install with:

```bash
sudo add-apt-repository ppa:stantonmatt/plasma-visual-screensaver
sudo apt update
sudo apt install plasma-visual-screensaver
```

The PPA package upgrades an existing standalone `.deb` installation without
resetting preferences. Future releases arrive through the computer's normal
update tools. See [PPA.md](PPA.md) for migration, removal, and maintainer
release instructions.

```bash
sudo apt remove plasma-visual-screensaver
```

Removal also leaves your settings available for a later reinstall. To remove
those separately:

```bash
rm ~/.config/plasma-visual-screensaverrc
```

## Presentation frame timing

Build Release, then run:

```bash
./scripts/frame-timing.sh --duration 300 --output-dir ~/.cache/agent-scratch/plasma-wayland-screensaver/frame-baseline
```

The script runs maximum
Snakes density, trails and intelligence at 30 FPS and auto on one and two
3440×1440 virtual KWin outputs. It uses a private D-Bus session with service
autoactivation disabled, fresh config/home/runtime directories, and no inherited
desktop display or bus. Failure stops the run; there is no real-desktop fallback.
Use `--outputs 1` or `--rates 30` to select a subset, and `--binary PATH` for a
binary outside `build-frametiming/bin/`. Each run saves raw CSV, logs and a JSON
summary with per-window interval/tick/sync/render percentiles, interval histograms,
mean intervals, observed submission rates, deadline counts, RSS and process CPU
usage. Initial five seconds are excluded from frame metrics. Reanalyze saved CSV
and logs with `--summarize-only --output-dir PATH` (use `--warmup` to override the
exclusion period).

CI compares the freshly built package (A) against the latest GitHub release (B)
on the same runner for both forced Vulkan (lavapipe) and OpenGL (llvmpipe).
The release is extracted to a separate prefix without replacing the installed
candidate. Four 30-second runs use three 640×360 outputs in B/A/A/B order, each
excluding five seconds of warmup. The symmetric run order reduces bias from
gradual runner load changes. Each window's mean candidate frame count must
be at least 90% of its baseline mean; the 10% allowance accommodates residual
shared-runner noise (historical unpaired Vulkan counts varied by up to 7.6%,
and OpenGL by up to 25.1%). This initial allowance needs calibration with paired
CI results; independent runner samples do not estimate paired noise.
Every candidate run also requires at least 70% of expected frames and a median
interval within 25% of the target. Missing releases, download failures, or an
unusable release trace produce a warning and retain the absolute checks.
Both builds' CSV, summaries, compositor/app logs, release identity, and the
comparison JSON are uploaded together, with a per-window comparison table in
the job log.

Reproduce one candidate measurement with
`--graphics-api vulkan --render-loop basic --outputs 3 --rates 60 --width 640 --height 360
--duration 30 --warmup 5 --min-frame-ratio 0.7 --check`.
Use `scripts/ci-frame-cadence.sh CANDIDATE_BINARY BASELINE_BINARY GRAPHICS_API OUTPUT_DIR`
for the interleaved runs (an empty baseline path selects the absolute fallback),
or `python3 scripts/compare-frame-timing.py --help` to compare saved summaries.
A candidate backend fallback also fails the run.
The Vulkan check also verifies each initialized scene graph uses a render thread
and swap interval zero, even when the harness supplies the `basic` override.
The expected cadence uses each output's advertised refresh and the clock's
whole-refresh divisor. KWin's virtual CLI exposes one fixed refresh rate;
this check does not reproduce mixed-refresh hardware outputs.

`PVS_FRAME_TRACE=/path/frames.csv` enables buffered tracing; unset, no timing
hooks or resource timer are installed. `PVS_FRAME_TRACE_DURATION_MS` additionally
makes `--preview` a timed measurement without desktop inhibition services.
Frames record monotonic nanoseconds at Qt `frameSwapped`, synchronous GUI tick
work and physics steps consumed by scene-graph synchronization. Sync includes
`updatePaintNode`; render measures CPU command recording. These are swap/submission
measurements on virtual outputs, not physical scanout or GPU execution times.
Raw deadline counts include sub-millisecond jitter, so summaries also report a
1 ms tolerance. A late interval does not establish a skipped frame; the slot
estimate rounds to the nearest nominal interval. Compare the mean and histogram
with the median: periodic short corrections can preserve average FPS while
most intervals are late. Advertised refresh comes from `QScreen`; swap cadence
alone cannot establish the virtual compositor's actual refresh.

Auto retains the Snakes 60 FPS cap. The clock keeps an absolute refresh grid
anchored at its first swap and starts work one refresh before each selected
presentation slot. Later submissions do not move that grid, since submission
latency is not display phase. Missing swap feedback uses absolute timer pacing;
feedback recovery or an advertised refresh change establishes a fresh grid.
Traces additionally record the wake deadline, tick and update-request timestamps,
predicted presentation, queued swap-callback timestamp and cumulative timer
fallback count. Summaries show wake lateness, request-to-swap time and prediction
error; pacing timestamps describe the last tick consumed by a sync. These fields
distinguish scheduling delay from backend latency without physical presentation
feedback.
The buffer is written at graceful exit and contributes to sampled RSS.

## Long-run Slithering Snakes benchmark

Run the Rust simulation benchmark and native renderer benchmarks:

```bash
./scripts/benchmark-snakes.sh
```

The script configures a Release build under `build-snakes-benchmark`, runs the
Rust `bench_mechanics` (mechanics only) and `ai_scorecard` (production AI)
examples with the distribution toolchain in frozen/offline mode, and measures native frame synchronization and scene-graph geometry for a
mature 14-snake, 400-particle fixture. It saves a log and three-sample renderer
CSV under `benchmark-results/`. Set `SNAKE_BENCHMARK_BUILD_DIR` to reuse another
Release build, or `SNAKE_BENCHMARK_RESULTS_DIR` to select the output directory.
Geometry measurements include interpolation and CPU tessellation; they exclude
GPU execution and compositor time. Frame synchronization reads caller-owned ABI
records without QML conversion or per-viewport simulation copies.

## Manual Wayland test checklist

Automated tests cover configuration validation/persistence and controller state
transitions. The compositor-dependent behavior needs a real Plasma Wayland
session:

1. Confirm `echo "$XDG_SESSION_TYPE"` prints `wayland` and start `--preview`.
   Verify every connected monitor is covered and panels/windows are not visible.
2. Test keyboard, pointer movement/button/wheel, touchscreen, and tablet input
   separately. One event must dismiss all outputs without passing a meaningful
   action to the underlying application.
3. Preview again, then connect and disconnect a monitor. The new output should
   gain a surface and a removed output must disappear without a crash.
4. While active, change resolution, scale, rotation, and monitor arrangement in
   Plasma settings. Every output should remain completely covered.
5. Toggle panel coverage. When enabled, no taskbar or panel pixels should remain
   visible; disabling it should leave panel-reserved areas uncovered.
6. Select independent, synchronized, and seamless monitor behavior. With
   Bouncing Balls and seamless mode, verify balls cross a connected monitor
   boundary, bounce from unequal outer edges, and never disappear into a
   non-existent part of a stepped or gapped layout.
7. Combine every animation with each background and palette. Exercise each
   contextual speed, density/detail, scale, and trail/glow control. For Bouncing
   Balls, test counts 1 and 20, upward/zero/downward gravity, low/high
   elasticity, and collisions on/off. Test every Clock choice (Off, Centered and
   the three drifting speeds), all frame rates, and reduced motion. Test automatic refresh and several fixed caps, including 15, 60,
   144, and 240 fps. Moving items must freeze under reduced motion.
8. Confirm that the About page in Settings shows the same version as
   `plasma-visual-screensaver --version`, then select **Check for Updates** and
   verify that KDE Discover opens its system update page.
9. Let the configured idle interval expire naturally. Confirm activity dismisses
   it and that another complete idle interval activates it again. Repeat while
   `systemd-inhibit --what=idle sleep 1h` runs: the overlay must not appear until
   a complete interval after stopping that command.
10. Suspend and resume both while waiting and while preview is active. Confirm no
   stale overlay or inhibitor remains after resume. (The active inhibitor may
   intentionally defer an automatic suspend until dismissal.)
11. Run `plasma-visual-screensaver --quit` and verify the process exits. Start it
   again and confirm settings persisted.
12. Use `busctl --user list | grep -E 'portal|ScreenSaver|PowerManagement'` to check
   the portal and fallback services. Confirm idle inhibition with
   `busctl --user get-property org.kde.Solid.PowerManagement /org/kde/Solid/PowerManagement/PolicyAgent org.kde.Solid.PowerManagement.PolicyAgent ActiveInhibitions`:
   the overlay's inhibition should appear only while active and disappear after
   every dismissal and failed activation.

## Troubleshooting

- **Graphics problems or growing memory on NVIDIA Wayland:** startup logs show
  `PVS graphics backend: opengl` by default. The app works around the
  egl-wayland2 release-event leak by draining its swapchain queue while retaining
  explicit sync on source-verified 1.0.1, 1.0.2 and main (1.0.3). Other/unknown
  versions or uncertain loader resolution fall back to `__NV_DISABLE_EXPLICIT_SYNC=1`.
  On the reference desktop with three RTX 4090 outputs, CPU use dropped from
  22.8% to 9.8% of one core with flat memory and better frame pacing.
  `PVS_EGL_LEAK_FIX=drain|noexplicit|off` selects the policy in a fresh process.
  Drain must log `PVS EGL drain: active wl_surface=N` for each rendering surface.
  Look for `PVS NVIDIA EGL Wayland workaround:` in startup logs. Other EGL
  platforms and user-set EGL/explicit-sync overrides are preserved. Start a
  fresh process with `PVS_KEEP_EGL_WAYLAND2=1` or `--keep-egl-wayland2` to opt out.
  Vulkan is experimental:
  it is known to stall without presenting frames on NVIDIA with layer-shell
  overlays across multiple monitors. To opt in, start a fresh process with
  `--graphics-api vulkan`, `PVS_GRAPHICS_API=vulkan` or `QSG_RHI_BACKEND=vulkan`;
  Qt's `QSG_RHI_BACKEND` and `QT_QUICK_BACKEND` overrides take precedence.
  Vulkan needs `libvulkan1` and a working driver
  (Mesa: `mesa-vulkan-drivers`; NVIDIA: its matching Vulkan ICD). See
  [memory investigation and desktop verification](docs/snakes-gpu-memory.md).
  Vulkan uses the threaded render loop and swap interval zero to avoid
  per-output FIFO/Wayland callback waits blocking the GUI thread; the
  presentation clock still limits updates. A driver without MAILBOX or
  IMMEDIATE presentation support falls back to OpenGL. The Vulkan path
  overrides `QSG_RENDER_LOOP`; OpenGL keeps its existing basic render loop
  on Wayland and unchanged pacing, honoring `QSG_RENDER_LOOP` overrides.
- **Preview immediately disappears:** a real input/resume event arrived as the
  overlay appeared. Stop touching input devices and retry. KIdleTime deliberately
  treats the first activity as dismissal.
- **“Refusing to activate without a power/display inhibitor”:** ensure
  `xdg-desktop-portal`, `xdg-desktop-portal-kde`, and PowerDevil are running in
  the user session. Inspect `journalctl --user -b` for portal/PowerDevil errors.
- **A monitor is not covered:** confirm the session is Wayland, check
  `kscreen-doctor -o`, then retry after restarting the process. LayerShellQt and
  KWin must both support the layer-shell protocol.
- **No idle activation:** use `qdbus6 org.kde.KIdleTime /KIdleTime` only for
  diagnostics if available, and check process logs. `Postponing screensaver`
  means that another application is keeping the display awake; the
  `ActiveInhibitions` query above names it as an `idle` inhibition. Do not
  disable Plasma's lock or power settings to diagnose this application.
- **Animation looks uneven:** select “Match each monitor” and confirm Plasma is
  actually using the expected modes with `kscreen-doctor -o`. For diagnostics,
  run a preview with `QSG_RENDER_TIMING=1`; `perWindowFrameDelta` reports the
  measured render cadence. Fixed caps intentionally trade smoothness for power.
- **The service restarted by itself:** after a crash or a frozen overlay,
  `systemctl --user status app-org.kde.plasmavisualscreensaver@autostart` and
  `journalctl --user` show the cause; `status=9/KILL` is the hang guard. Five
  failures within two hours stop the retries until the next login. After fixing
  the cause, `systemctl --user reset-failed` on that unit lets it start again.
- **Autostart cannot find a user-local binary:** add `~/.local/bin` to the
  environment imported by the Plasma user session, or use a system-wide install.

## API references used

- [KIdleTime API](https://api.kde.org/kidletime.html)
- [LayerShellQt usage and CMake target](https://api.kde.org/legacy/plasma/layer-shell-qt/html/dir_f3eec1e9e98e02e34c8efeb863b66c5f.html)
- [Qt `QGuiApplication` screen lifecycle](https://doc.qt.io/qt-6/qguiapplication.html)
- [Qt `QScreen` geometry signals](https://doc.qt.io/qt-6/qscreen.html)
- [Qt Quick scene graph and render loops](https://doc.qt.io/qt-6/qtquick-visualcanvas-scenegraph.html)
- [Qt `QSGGeometry` allocation and retained vertex counts](https://doc.qt.io/qt-6/qsggeometry.html)
- [Qt `QWindow::requestUpdate()`](https://doc.qt.io/qt-6/qwindow.html#requestUpdate)
- [XDG Desktop Portal Inhibit API](https://flatpak.github.io/xdg-desktop-portal/docs/doc-org.freedesktop.portal.Inhibit.html)
