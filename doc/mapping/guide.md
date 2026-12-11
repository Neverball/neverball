# Neverball mapping guide

## Requirements

  * Neverball - https://neverball.org
  * TrenchBroom - https://trenchbroom.github.io

## Neverball mapping vs Quake mapping

For those familiar with Quake engine mapping, go ahead and forget most of it. Neverball mapping has significantly fewer restrictions than Quake mapping. 

Some important differences are as follows: 

  * The scale differs. In Quake there are 8 units to a foot. In Neverball there are 64 units to a meter. The default major grid in radiant marks 64 units, so meters are easy to work with. 
  * Neverball maps need not be closed. Neverball environments are generally entirely visible all of the time, so all the attention paid to visibility by Quake becomes unnecessary. Maps don't leak. 
  * Brushes are referred to as "lumps". They may overlap. In fact, it is sometimes advantageous to overlap lumps. 
  * Shaders do not modify geometry. The textures you apply are the textures that appear in Neverball. 
  * No curves. Neverball physics doesn't consider them. See [curveball](https://neverball.org/blog/more-curves-yes-please) for info on generating curvy structures using brush geometry.
  * No lights. All lighting is dynamic.

## Editing Brushes

Please refer to the [Editing recommendations](editing.md) for instructions on what **NOT TO DO!** and advanced techniques.

## Textures

See [Adding Material](Material.md) section if you want create new textures.

## Entities

Create [entities](entities.md) with a right click in the desired location, then select the entity name from the contextual menu.

## Compiling maps

Assume the map is named funkyball.map. Process it into a .sol with the following command. The first item specified is the input .map from Radiant, the second gives the location of the mtrl directory.

```
mapc funkyball.map ~/neverball/data

  mtrl  vert  edge  side  texc  geom  lump  path  node
    10   552  1086   130   277   854   132     0    33
  body  coin  goal  view  jump  swch  ball  char  indx
     1    18     1     1     0     0     1    84  4286   115
```

## Adding maps to Neverball

Neverball levels are organized into sets which are defined in .txt files in the "data/" directory. These text files are a bit complex, so take example on the existing files of the initial sets. Any files referenced in these text files must reside in the "data/" diretory. The main directories in "data" are by convention:

    data/
    |
    +--- back/                     (static backgrounds)
    |
    +--- bgm/                      (music)
    |
    +--- map-name_of_the_set/      (compiled maps)
    |
    +--- map-back/                 (animated backgrounds)
    |
    +--- shot-name_of_the_set/     (screenshots)

### Set file

To create a level set, you must create a set file.

Let's look at an example. Here is *set-easy.txt*:

```
version 2
name Neverball Easy
desc Difficulty: Beginner through Intermediate\\25 levels with a smooth learning curve.\Read level introductions for gameplay tips.\ \
shot shot-easy/easy.jpg
time_hs 36000 60000 180000
coin_hs 1800 1200 0
level map-easy/easy.sol
level map-easy/peasy.sol
...
```

The set file must always be named `set-<id>.txt`. The set file must always have `version 2` as the first line.

You must specify a `name` and at least one `level` for your level set. The rest of the keys are optional.

Choose your level set ID wisely. The game will read your set ID from the `<id>` portion of the set file name `set-<id>.txt`. The set ID will be used to write high-score files and identify your level set amongst others.

If you want your level sets to appear side by side in-game, avoid using your level set name as the set ID. Instead, use your username or something else that's more permanent, for example, `set-guy1.txt`, `set-guy2.txt`, etc.

### Level shots

A level shot is a screen-shot of a level without the ball or any coins visible. It is used to preview a level in the level selection screen. There are two ways to acquire a level shot: per level, and per set.

If you take the per-level approach, you must follow these two rules :

  * set your game window to a 4:3 aspect ratio prior to taking any screenshots 
  * once taken, resize your screenshots to a power-of-two width and height

Per-set level shots do both of these for your automatically.

To acquire a single level shot, press `F10` at the level's intro screen. This will clear the HUD and all entities. Then, press `F12` to take a screen-shot normally. Rename the screen-shot as needed and resize it to a power-of-two width and height. 

To capture level shots for an entire set, go to the set's selection screen and press `F8`. This will iterate through all levels and automatically take a screen-shot of each. The resulting PNG files be stored under `~/.neverball/Screenshots/shot-<id>`.