# RHC_RPG

An Unreal Engine 5 action RPG portfolio project (C++ and Blueprints).

## Setup

Some third-party assets used by the levels are not included in this repository because their licenses don't allow redistribution. After cloning, install them from [Fab](https://www.fab.com/) and add them to the project so they end up at these paths:

| Asset pack | Expected folder |
| --- | --- |
| Dungeon Modular V1 | `Content/Dungeon_Modular_V1/` |
| Ancient Treasures | `Content/AncientTreasures/` |
| Sword Trail VFX | `Content/SwordTrailVFX/` |

Without them, the C++ code still builds, but levels that use these meshes and textures will show missing assets.

Large binary assets (`*.uasset`, `*.umap`) are stored with [Git LFS](https://git-lfs.com/). Install it before cloning:

```bash
git lfs install
```
