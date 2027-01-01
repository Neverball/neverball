# Neverball

Tilt the  floor to roll a  ball through an obstacle  course within the
given  time.  If  the  ball falls  or time  expires, a ball is lost.

Collect coins to unlock the exit  and earn extra balls.  Red coins are
worth 5.  Blue coins are worth 10.  A ball is awarded for 100 coins.

## How To Use The Source

### Requirements

| Name      |                                        |
| --------- | -------------------------------------- |
| SDL 2.0   | https://github.com/libsdl-org/SDL      |
| SDL2_ttf  | https://github.com/libsdl-org/SDL_ttf  |
| libvorbis | https://xiph.org/vorbis                |
| libpng    | https://libpng.org/pub/png/libpng.html |
| libjpeg   | https://ijg.org                        |
| libcurl   | optional, see below                    |
| libintl   | optional, see below                    |

### Compilation

Under Unix and Linux, and Windows, simply run:

```shell
make
```

Under Windows, install the MSYS2 environment first.

When things don't work, read the compiler output starting from the top - this will tell you if you're missing a library or a tool.

### Optional features

Optional features can be enabled at compile time by passing one or more additional arguments to `make`. Most of these features require additional libraries to be installed.

#### `make ENABLE_NLS=0`

Native language support.  This is  enabled by default. Requires an
additional library on non-GLIBC systems.

Library | URL
--------|----
libintl | http://www.gnu.org/software/gettext/

#### `make ENABLE_FETCH=curl`

Use `libcurl` for downloading addons. This is enabled by default. Set
this to any other value (e.g., ENABLE_FETCH=0) to disable downloads.

Library | URL
--------|----
libcurl | https://curl.se/libcurl/

#### `make ENABLE_HMD=openhmd`

Head-mounted display support (including the Oculus Rift).

Library | URL
--------|----
OpenHMD | http://openhmd.net/

#### `make ENABLE_HMD=libovr`

Oculus Rift support.

Library | URL
--------|----
Oculus SDK | https://developer.oculusvr.com/

#### `make ENABLE_RADIANT_CONSOLE=1`

Map compiler output to Radiant console.

Library | URL
--------|----
SDL2_net | http://www.libsdl.org/projects/SDL_net/

### Installation

By default, an uninstalled build may be executed in place. A system-wide installation on Linux would probably copy the game to `/opt/neverball`.

### Distribution

The `dist` folder contains some miscellaneous files:

- `.desktop` files
- high resolution icons in PNG, SVG and ICO formats


## How To Play

Click *Play* to begin.


### On a Computer

Mouse motion  tilts  the  floor.  Mouse  buttons  rotate  the  camera.

Keyboard is also supported.


### On a Touch Screen

Swipe the left side of the screen to tilt the floor. Swipe  the  right
side of the screen to rotate the camera.  You  can  switch  the  touch
control scheme in the in-game *Options*.

## User Folder

Neverball creates a folder on your system. This  folder  contains  the
`neverballrc` config file, your replays, addons, screenshots, and high
scores.

Under Unix, Linux, and macOS this  folder  is  created  in  your  home
directory at `~/.neverball`.

Under Windows it is created at `Documents\My Games\Neverball`.

## Mouse Controls

These are the default mouse controls. Some of these  are  reassignable
via the `neverballrc` config file.

Button | Option | Action
-------|--------|-------
Left  | `mouse_camera_l` | Rotate the view left
Right | `mouse_camera_r` | Rotate the view right
Middle | `mouse_camera_toggle` | Toggle between camera 1 and camera 3
none | `mouse_camera_1` | Chase Camera
none | `mouse_camera_2` | Lazy Camera
none | `mouse_camera_3` | Manual Camera

Accepted values for the button mappings are: `none` (for no  mapping),
`left`, `right`, `middle` or a numeric mouse button index.

Holding down  both  view  rotation  buttons  freezes  camera  rotation
similar to the **Manual Camera**.

Other options that apply to mouse controls:

* `mouse_sense 300`

    This key corresponds  to  *Mouse  Sensitivity*  in  the  *Options*
    screen.

    This key controls mouse sensitivity. The value gives the number of
    screen pixels the pointer must move to rotate  the  floor  through
    its entire range. A smaller number means more sensitive.

* `mouse_invert 0`

    This key inverts the vertical mouse axis if set to `1`.

## Keyboard Controls

The following keyboard controls are defined by default; some  of  them
can be reassigned via the `neverballrc` config file.

Key   | Option | Action
------|--------|-------
Esc   | | Pause and resume / Exit
Space | | Web: pause and resume
Enter | | Perform selected action
1     | `key_camera_1` | Chase Camera
2     | `key_camera_2` | Lazy Camera
3     | `key_camera_3` | Manual Camera
E     | `key_camera_toggle` | Toggle between camera 1 and camera 3
F5    | | Dev: toggle lookaround mode
F6    | | Dev: toggle wireframe mode
F7    | | Dev: reload lights and materials
F8    | | Dev: snap level shots for an entire set
F9    | `fps` | Toggle FPS counter
F10   | | Hide HUD
F11   | | Toggle fullscreen
F12   | | Snap a screenshot
Up    | `key_camera_forward` | Tilt the floor forward
Down  | `key_camera_backward` | Tilt the floor backward
Left  | `key_camera_left` | Tilt the floor left
Right | `key_camera_right` | Tilt the floor right
D     | `key_camera_r` | Rotate the view right
S     | `key_camera_l` | Rotate the view left
Shift | `key_rotate_fast` | Fast camera rotation
R     | `key_restart` | Restart the current level
Tab   | `key_score_next` | Cycle through highscores in the score table
[     | | Previous page on paginated screens
]     | | Next page on paginated screens

## Gamepad controls

Full game controller support with hotplug detection is  available  out
of the box on all platforms, including on build/platform  combos  such
as on the web version running on a mobile device. Axis/button mappings
are reassignable via the in-game *Options* -> *Controls* ->  *Gamepad*
screen.

Here are the joystick-related `neverballrc` options recognized by  the
game:

* `joystick_axis_x0 0`\
`joystick_axis_y0 1`

    Maps device axes to Neverball stick 0 (left stick).

* `joystick_axis_x1 3`\
`joystick_axis_y1 4`

    Maps device axes to Neverball stick 1 (right stick).

* `joystick_axis_x0_invert 0`\
`joystick_axis_y0_invert 0`\
`joystick_axis_x1_invert 0`\
`joystick_axis_y1_invert 0`

    Inverts a stick axis when set to `1`.

* `joystick_button_a 0`\
`joystick_button_b 1`\
`joystick_button_x 2`\
`joystick_button_y 3`\
`joystick_button_l1 4`\
`joystick_button_r1 5`\
`joystick_button_l2 -1`\
`joystick_button_r2 -1`\
`joystick_button_select 6`\
`joystick_button_start 7`

    Maps device buttons to Neverball buttons.

## Touch Controls

Neverball supports three touch input modes:

- **Left Tilt**: left side controls tilt, right side controls camera.
- **Right Tilt**: left side controls camera, right side controls tilt.
- **Dynamic**: first touch point on the device controls the tilt;  add
  a second touch point to control the camera.

Set **Invert Rotation** to **On** to invert the rotation of the camera
controls.

Other `neverballrc` options:

* `touch_sense 150`

    This key corresponds  to  *Touch  Sensitivity*  in  the  *Options*
    screen.

    See `mouse_sense` for a description of accepted values.

## Camera Presets

There are multiple configurable camera  presets.  The  three  default  camera
behaviors are as follows:

**Chase camera** stays behind the ball by cueing off of  the  velocity
of the ball. It is very responsive, but sometimes confusing.

**Lazy camera** chases a point a set distance from  the  ball.  It  is
seldom surprising, but at times it is not sufficiently responsive.

**Manual camera** does not rotate except by player command.

## Level Progression

Levels are organized into level sets. There are two game modes or ways
of progressing  through  the  levels:  the  **Normal  mode**  and  the
**Challenge mode**.

### Normal Mode

In **Normal Mode**, select any unlocked level from a level set to play
it. Complete the level to unlock the next level in the sequence.

### Challenge Mode

In **Challenge Mode**, your goal is to complete all of the  levels  in
the level set in one sitting. You always start from  the  first  level
and have a limited number of balls. The game ends once the  balls  run
out or all the levels have been completed.

Collect coins to earn extra balls. A ball is awarded for 100 coins.

A level set score is recorded upon completion.

### Bonus Levels

A set may contain a number of bonus levels. Bonus levels are  unlocked
by playing **Challenge Mode** and completing the levels that  lead  up
to the bonus level. The bonus level itself is skipped  (not  playable)
in **Challenge Mode**. After  unlocking  a  bonus  level,  it  becomes
playable in **Normal Mode**.


## Addons

Use the in-game addon screen to browse,  download  and  manage  addons
created by the Neverball community. These addons are  downloaded  into
the `Downloads` folder within the user folder.

Sometimes Neverball addons are distributed as `.zip` files.  A  zipped
addon can be installed by placing it in  the  user  folder.  Neverball
will see the addon after a restart.

> [!NOTE]
> Do not place the addon in the `Downloads` folder.

## Screenshots

Screenshots taken in-game with the `F12` key are stored in PNG  format
in the user folder under `Screenshots`.


## High Scores

The top  three fastest  times through each  level, the top  three coin
scores  and the top  three fastest  unlock scores  for each  level are
stored in the `Scores` folder within the user folder.

The top three  fastest times and most coins scores  for each level set
are also stored.  To achieve a set score, the player must play through
all levels of a set in **Challenge mode**.

The total set time will  include time spent during both successful and
unsuccessful level plays, thus  time-outs and fall-outs  count against
the total time.


## Replays

Click *Save Replay* on the level end screen to save a replay  of  your
run. Your most recent run is automatically  saved  to  a  replay  file
named `Last`. Saving a replay renames the `Last` replay to your chosen
name.

Replay files are stored  in  the  `Replays`  folder  within  the  user
folder. They may be copied freely. To view a downloaded replay, simply
open it with Neverball. You may also place it in the `Replays`  folder
and it will appear in the in-game *Replay* screen.


## Configuration

Game settings are stored in the file `neverballrc` in the user folder.
This file is created when the game exits.  It  consists  of  key-value
pairs. Some  of  these  values  are  configurable  using  the  in-game
*Options* screen. Other  meaningful  keys  and  their  default  values
follow.

* `width 800`\
`height 600`

    These keys determine the effective display resolution. If for  any
    reason the resolution you're looking for isn't  available  in  the
    in-game *Options*, you can modify these values instead.

    The game will listen for window resize  events  and  update  these
    values to match.

    These keys correspond to *Resolution* in the *Options* screen.

* `fullscreen 0`

    Set to `1` to start the game in fullscreen.

    This key corresponds to *Fullscreen* in the *Options* screen.

* `display 0`

    Selects on which display/monitor the game window is placed.

    The game will listen for display change  events  and  update  this
    value to match.

    This key corresponds to *Display* in the *Options* screen.

* `camera_N_speed`\
`camera_N_torque`\
`camera_N_free_rotate`\
`camera_N_velocity_xz`\
`camera_N_rotate_max`

    These options configure physics and behavior parameters per camera
    slot N (for camera 1, 2, or 3):

    * `camera_N_speed`

        Controls how quickly the camera automatically rotates to align
        behind the direction the ball is moving (-1 disables auto-chase
        for manual rotation, 0 sets lazy tracking, 250 is standard).

    * `camera_N_torque`

        Determines how aggressively the camera follows velocity changes.
        Set to 1 for classic torque where higher ball speeds pull the
        camera faster for hyper-responsive tracking, or 0 for uniform
        tracking speed regardless of ball velocity.

    * `camera_N_free_rotate`

        Controls automatic tracking during manual rotation. Set to 1 to
        allow free manual rotation (pausing auto-chasing while turning
        using keys or mouse buttons), or 0 to keep auto-chase pulling
        continuously while rotating.

    * `camera_N_velocity_xz`

        Controls whether camera tracking flattens the velocity vector.
        Set to 1 to track velocity strictly on the horizontal XZ ground plane
        (setting vy = 0), or 0 to track full 3D velocity vectors (allowing
        vertical jumps and falls to tilt the camera along 1.4.0 classic flight paths).

    * `camera_N_rotate_max`

        Controls how fast manual camera rotation speeds up when rolling
        at high speeds. Set to 150 (the default) so rotation speeds up
        smoothly when the ball moves fast, or 100 to keep manual rotation
        at a steady, fixed speed regardless of how fast the ball rolls.

    **Historical camera presets**

    To configure any camera slot (e.g., camera 1) for 1.4 Classic:
    ```
    camera_1_speed       250
    camera_1_torque      1
    camera_1_free_rotate 0
    camera_1_velocity_xz 0
    camera_1_rotate_max  100
    ```

    To configure any camera slot (e.g., camera 1) for 1.6 Classic:

    ```
    camera_1_speed       250
    camera_1_torque      0
    camera_1_free_rotate 1
    camera_1_velocity_xz 1
    camera_1_rotate_max  100
    ```

* `view_fov 50`\
`view_dp  75`\
`view_dc  25`\
`view_dz  200`

    These keys  define the view of the ball.  They give  the field
    of view in degrees,  the height of the view point,  the height
    of the view center,  and the horizontal distance from the ball
    in centimeters, respectively.  (The ball is  50 centimeters in
    diameter in most levels.)

    The default values  for these keys changed with version 1.2.6.
    Some players may be interested in using the  old values.  They
    were as follows:

    ```
    view_fov 40
    view_dp  400
    view_dc  0
    view_dz  600
    ```

* `rotate_fast 300`\
`rotate_slow 150`

    These keys control the rate of camera rotation.  Roughly, they
    give  the rate  of lateral  camera motion  in  centimeters per
    seconds,  so the  actual rotation  rate depends  upon view_dz,
    above.  The fast rate is used when the Shift key is held down.

* `touch_rotate 16`

    (Touchscreen only)  Defines the fraction of the screen that you
    need to swipe across to reach rotate_slow rotation speed. E.g.,
    a value of 16 means 1/16  of  screen.  You can swipe farther to
    reach the rotate_fast rotation speed.

* `ball_file ball/basic-ball/basic-ball`

    This key determines the model used for the ball.

* `replay_name %s-%l`

    This  key specifies  the  format of  the  default replay  name
    generated when saving replays.

    The value  of `replay_name`  can include regular  characters and
    special  character sequences  which act  as place-holders  for
    certain "dynamic" text.  These sequences are recognised:

    Var | Value
    ----|------
    `%s`  | current set identifier (such as "easy" or "mym")
    `%l`  | current level identifier (such as "03" or "IV")
    `%%`  | single percentage sign

    Any other sequence starting with `%` is ignored.

    The resulting  replay name is  also suffixed by  an underscore
    and  a unique  2-digit number  to avoid  name collisions  with
    existing replays.

* `stats 0`

    This  key enables  print-out (to  standard output)  of running
    statistics of  the current  frame time  and frames-per-second,
    averaged over one second.  Most people won't need this.

* `screenshot 0`

    This key  holds the current  screenshot index.  The  number is
    incremented every time a  new screenshot is taken (by pressing
    F12) and it is appended to the image file name.

* `stereo 0`

    This key  enables quad-buffered stereo viewing  for those with
    the hardware to support it.  `1` is on, `0` is off.

* `vsync 1`

    This key controls vertical blanking synchronization.  `1`  is  on,
    `0` is off.

* `multisample 0`

    This key enables multisample full-screen antialiasing.  Values
    can be 2,  4, 8, etc., and can be  overspecified; in such case
    the game  will search for  the highest level  of multisampling
    supported by  your hardware.  (The best  value eventually gets
    written to the config file.)

    This key corresponds to *Antialiasing* in the *Options* screen.

* `mipmap 1`\
`aniso  8`

    These  keys  control  mipmapping  and  anisotropic  filtering,
    respectively.

    With mipmapping, smaller versions of  each texture are kept in
    video  memory, and  are referenced  when a  texture is  viewed
    from  a distance.   This  improves video  cache coherence  and
    eliminates texture  "swimming" on detailed textures  when seen
    from afar.  To disable mipmapping, set mipmap to `0`.

    Related to mipmapping is anisotropic filtering.  "Anisotropic"
    basically means "not the same from all directions".  It refers
    to  cases where  a texture  might need  to be  compressed more
    vertically than  horizontally.  For  example, if a  texture is
    applied  to a  flat surface  and seen  from far  away then  it
    appears  much wider  than high.   Anisotropic filtering  takes
    care of this.  Its level is expressed as a small power of two.
    To disable  it, set  aniso to 0.  If  you have  weak hardware,
    this feature won't do anything.

## Wiimote Support

Neverball has not one, but two ways to enable  Wiimote  support.  Pick
your poison!

### `make ENABLE_TILT=wii`

> [!WARNING]
> This section  documents  the  original  Neverball  Wii  tilt  driver
> written by @rlk (in 2008). It is unlikely  that  it  works  and  you
> should try `ENABLE_TILT=wiiuse` instead.

To build this, you likely need these:

Lib        | URL
-----------|----
BlueZ      | https://www.bluez.org
libwiimote | https://libwiimote.sourceforge.net


To use it, first make sure you've set up all the Bluetooth mumbo-jumbo
in your kernel  and what-not.  Once this is done,  you'll need to find
out your Wiimote's address like this:

    $ hcitool scan
    Scanning ...
            00:1B:7A:3E:45:7F       Nintendo RVL-CNT-01

This  hexadecimal   string  must  go   in  the  neverballrc   file  as
`wiimote_addr 00:1B:7A:3E:45:7F` so that the game knows that there's a
Wiimote to be used.

Now, when  you start the game  everything will proceed normally  but a
background thread  will place your Bluetooth  device into discoverable
mode.  You've got about  15 seconds to press 1 and  2 on your wiimote.
The Wiimote's LEDs will flash, and once the game makes friends with it
the Player 1 LED will be lit.  If you don't activate your Wiimote then
the  game  will  behave  normally and  the  Bluetooth  discovery  will
eventually time out.

From  there,  the  Wiimote  digital  pad works  like  a  joystick  for
navigating menus.  A and  B buttons are the A and  B buttons.  Home is
Pause.  Plus and  Minus are camera rotation controls.   Also, the tilt
sensor controls the floor.

The  Wiimote tilt  sensor is  a  surprisingly noisy  device, so  heavy
filtering is applied to the input.   For this reason, the controls may
feel sluggish.  This might improve with  an IR sensor bar, but has not
been tested.

Here are the `neverballrc` options recognized by this tilt driver:

* `wiimote_addr`

    This key  specifies the address  of your Nintendo  Wii Remote.

### `make ENABLE_TILT=wiiuse`

> [!NOTE]
> This tilt driver was contributed by @nicolaschaufette in  2020  (see
> https://github.com/Neverball/neverball/pull/201), so it likely works
> better than `ENABLE_TILT=wii`.

You'll likely need this to compile the driver:

Lib | URL
----|----
wiiuse | https://github.com/wiiuse/wiiuse

Here are the `neverballrc` options recognized by this tilt driver:

* `wiimote_pitch_sensitivity 100`\
`wiimote_roll_sensitivity 100`

    Set to higher than `100` to increase sensitivity, and lower than `100` to
    decrease it.

* `wiimote_invert_pitch 0`\
`wiimote_invert_roll 0`

    Invert an axis.

* `wiimote_smooth_alpha 50`

    A smoothing factor passed to the Wiiuse library to reduce jitter.

* `wiimote_hold_sideways 0`

    Set this to `1` to remap controls for a sideways orientation.

## Hillcrest Labs Loop Support

> [!WARNING]
> This driver was contributed around 2010 by rotajota. It appears that the Loop
> Pointer device was discontinued around 2019. Nobody knows if anything said
> here still applies.

To build:

```shell
make ENABLE_TILT=loop
```

Dependencies:

Lib | URL
----|----
libusb-1.0 | http://libusb.org/wiki/Libusb1.0
libfreespace | https://github.com/hcrest/libfreespace

To use a loop  to control the game, it must be  plugged in at startup.
If  the  loop  is  plugged  in,  it will  be  chosen  as  the  default
controller.   Hold  the  loop  upright,  and tilt  it  left/right  and
forward/backwards to control the  game.  Occasionally the sensors will
get miscalibrated;  to fix  this, simply  set the loop  on a  table or
stable surface for about 5 seconds, and the controls should be back to
normal.

When  not in game  mode, the  loop will  act like  a mouse  to control
menus.  When the  game is playing, the left  and right buttons control
the camera and the middle button will bring up a pause menu.

## Leap Motion Support

> [!WARNING]
> This driver was contributed by @libcg (see
> https://github.com/Neverball/neverball/pull/92). Be aware that the device
> was discontinued, the company no longer exists and the links are dead.

Leap Motion support on Linux:

```shell
make ENABLE_TILT=leapmotion
```

Lib | URL
----|----
Leap Motion V2 SDK | https://developer.leapmotion.com
