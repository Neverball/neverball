# Setup

## Setting up TrenchBroom for Neverball mapping

Here's a quick guide on setting up everything you need to start making levels.

1. Grab the most recent [Neverball build](https://neverball.org/download/).
    - On Windows, extract the `.zip` archive.
    - On macOS, drag `Neverball.app` to your Applications folder.
2. Grab the most recent [TrenchBroom build](https://github.com/TrenchBroom/TrenchBroom/releases/latest).
3. Locate the TrenchBroom custom games folder by following these steps:
    - Launch TrenchBroom.
    - Click **New map...**
    - Click **Open preferences...**
    - Click the small folder icon at the bottom of the games list. ![Open custom game configurations folder](img/trenchbroom.png)
4. Get the `TrenchBroom` folder from Neverball. Copy this folder into the TrenchBroom custom games folder and **rename it to `Neverball`**.
    - On Windows, the `TrenchBroom` folder is included in the Neverball `.zip` archive.
    - On macOS, this folder is included in the `.dmg` disk image.
5. Restart TrenchBroom to make it pick up the Neverball game config, navigate once again to **New map...** -> **Open preferences...**, locate **Neverball** in the list, and do the following:
    - Configure the game path. This path must be set to the Neverball `data` folder.
        - On Windows, the `data` folder is inside the extracted `.zip` folder.
        - On macOS, the `data` folder is inside the `Neverball.app` bundle; use **Cmd+Shift+G** in Finder to go to `/Applications/Neverball.app/`. The `data` folder is under `Contents/Resources/data`. ![TrenchBroom preferences](img/tb-config.png)
    - Configure the `mapc` location under **Compilation Tools**.
        - On Windows, `mapc.exe` is inside the extracted `.zip` folder.
        - On macOS, `mapc` is in the `Neverball.app` bundle under `Contents/MacOS/mapc`.
    - Click **Configure engines...** to configure Neverball and Neverputt executable locations. They are located in the same folder as `mapc`. ![TrenchBroom game engine preferences](img/tb-engines.png)

To confirm that things are working, at this point you can go back to the starting screen of TrenchBroom, click **New map...**, select **Neverball** and click **OK**. If the game config works, you should see a list of Neverball game objects in the **Entity Inspector** and Neverball textures in the **Face Inspector**. Then, as a final test, save your map somewhere on your system and, in the **Run** menu, select **Compile Map...**. This will open the compile dialog. Click **Compile**. Neverball should launch and you should arrive at a black screen that says *Standalone level*, which is your nearly empty map. If you get this far, everything is set up properly and you're ready to start mapping.