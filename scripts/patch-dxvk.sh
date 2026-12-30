#!/bin/bash
# Metal has no geometry shaders and cull distances, and MoltenVK refuses a device that asks for them.
# DXVK's Direct3D 9 part asks for both without needing them; CrossOver's own MoltenVK pretends to have them instead.
set -euo pipefail
source "$(dirname "$0")/env.sh"
f="$WORK/sources/dxvk/src/d3d9/d3d9_device.cpp"
for name in geometryShader shaderCullDistance; do
  sed -i "s/enabled\.core\.features\.$name = VK_TRUE;/enabled.core.features.$name = supported.core.features.$name;/" "$f"
  grep -q "$name = supported.core.features.$name;" "$f"
done
