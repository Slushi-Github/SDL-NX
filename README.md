
# Simple DirectMedia Layer (SDL) Version 2.0

https://www.libsdl.org/

Simple DirectMedia Layer is a cross-platform development library designed
to provide low level access to audio, keyboard, mouse, joystick, and graphics
hardware via OpenGL and Direct3D. It is used by video playback software,
emulators, and popular games including Valve's award winning catalog
and many Humble Bundle games.

More extensive documentation is available in the docs directory, starting
with README.md

Enjoy!

Sam Lantinga (slouken@libsdl.org)

## Nintendo Switch backend

This tree carries a Nintendo Switch video backend (SDL 2.28) maintained for
[lime-switch](https://github.com/Slushi-Github/lime-switch). Besides the
existing OpenGL ES path it adds an opt-in Vulkan backend that presents through
`VK_NN_vi_surface` on libnx's default `NWindow`, with a loaderless Vulkan
driver linked statically into the NRO (no dynamic loader or ICD).

Vulkan support builds on the work of:

- [mesa-switch](https://github.com/danfromtico/mesa-switch) by danfromtico:
  the loaderless Mesa/NVK build for Horizon, including its
  `VK_NN_vi_surface` WSI.
- [Mesa / NVK](https://www.mesa3d.org/): the NVK Vulkan driver and the
  `nv50_ir` Maxwell code path required by the Switch's GM20B.
- [nxvk](https://github.com/PalindromicBreadLoaf/nxvk) by PalindromicBreadLoaf:
  the Horizon port of NVK these builds derive from.
- [nvk-switch](https://github.com/jhuz0/nvk-switch) by jhuz0: the prebuilt,
  reproducible loaderless `libvulkan.a` that lime-switch stages and links,
  including the loader shim that makes NVK accept the Switch GPU
  (`NVK_I_WANT_A_BROKEN_VULKAN_DRIVER`; the driver is experimental on this
  hardware).
- [libnx](https://github.com/switchbrew/libnx) and
  [devkitPro](https://devkitpro.org/): `NWindow`, the `vi` services, the
  `VK_NN_vi_surface` headers and the toolchain.

