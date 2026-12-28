# AutoLevel Generator (starter project)

This is a Geode C++ project configured to build for **Android 64-bit** through GitHub Actions.

## Important honesty note
This is an early starter implementation. It adds an `AUTO` button in the editor and attempts to insert generated object strings. It has **not** been compiled or tested against your exact Geometry Dash / Geode versions. The generated Hard layout is an **Extreme Demon target**, not a verified Extreme Demon; difficulty ratings require extensive playtesting.

## Build with GitHub
1. Create a new GitHub repository.
2. Upload the contents of this folder (not the outer ZIP folder).
3. Open the repository's **Actions** tab.
4. Select **Build Android 64-bit Geode mod** and press **Run workflow** (or wait for the push build).
5. Open the completed run and download its build artifact.
6. If the build succeeds, extract the artifact and install the `.geode` file using Geode.

## Before using
- Check that your installed Geode version is compatible with the SDK version used by the workflow.
- The `geode` field in `mod.json` is set to `v5.0.0` as a starting target. If the build reports a Geode version mismatch, update it to the exact Geode version installed on your device.
- The `gd.android` field is `*`; this does not guarantee compatibility with every Geometry Dash version.
- Back up your level before generating objects. Generated objects are added to the currently open editor level.

## Install location
Geode's Android mods folder is usually:
`Android/media/com.geode.launcher/game/geode/mods/`

See the official Geode docs for current Android build/install instructions:
https://github.com/geode-sdk/docs/blob/main/getting-started/create-mod.md
