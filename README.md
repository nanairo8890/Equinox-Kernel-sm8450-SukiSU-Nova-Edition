<div align="center">

<img src="sukisu-nova-edition-banner.webp" alt="Equinox SukiSU Nova Edition by Nanairo8890" width="100%">

# Equinox SukiSU Nova Edition by Nanairo8890

**POCO F5 Pro / Redmi K60** · `mondrian` · Snapdragon 8+ Gen 1

**Developer:** [LF52406](https://github.com/LF52406) · **[Download builds](../../releases)**

</div>

---

> [!NOTE]
> This is the SukiSU Nova edition of Equinox, made by Nanairo8890 with LF52406's permission
> It is Equinox 5.10.269 with SukiSU Nova v3.0.0 (35000) built in instead of KernelSU-Next, SUSFS v2.4.0
> ported by hand to SukiSU Nova, NoMount v2.4.1 built in, BBR by default and DroidSpaces support
>
> The official Equinox builds are at [LF52406/Equinox-Kernel-sm8450](https://github.com/LF52406/Equinox-Kernel-sm8450)
> Report problems with this edition to Nanairo8890, not to LF52406 or the SukiSU Nova developers

Changelog: [English](CHANGELOG.en.txt) · [Español](CHANGELOG.es.txt) · [Português (Brasil)](CHANGELOG.pt-BR.txt) · [Русский](CHANGELOG.ru.txt)

## Install

1. Back up your boot partition
2. Optional: flash `Equinox-5.10.269-SukiSU-Nova-1.3-mondrian-checkonly.zip`, which only checks your ROM
3. Flash `Equinox-5.10.269-SukiSU-Nova-1.3-mondrian.zip` from recovery or a kernel flasher
4. Install the SukiSU Nova manager from the release, and the NoMount v2.4.1 metamodule if you use NoMount

The installer only replaces the kernel `Image`, after checking the ROM's `vendor_boot` and `vendor_dlkm` modules

## Status of 1.3

- Not booted on a phone yet
- Fixed: SUSFS per-app hiding now applies to apps, and SELinux hide works together with the SUSFS hooks
- NoMount updated to v2.4.1 (update the NoMount metamodule too) and SUSFS to the latest fixes of `gki-android12-5.10` (`fecbf96`)
- Same SukiSU Nova v3.0.0 with `c16b1693` and the same manager as 1.2

## Status of 1.2

- Not booted on a phone yet
- NoMount updated to v2.4.0 (update the NoMount metamodule too) and SUSFS to the latest v2.4.0 of `gki-android12-5.10` (`cfa08c38`)
- Same SukiSU Nova v3.0.0 with `c16b1693` and the same manager as 1.1

## Status of 1.1

- Not booted on a phone yet; 1.0 booted and checked on a POCO F5 Pro with Lunaris 3.12
- Adds the upstream fix `c16b1693` (exact symbol lookup stops at the first match) on top of SukiSU Nova v3.0.0
- Same manager as 1.0

## Status of 1.0

- Booted and checked on a POCO F5 Pro with Lunaris 3.12
- Same exported symbol table as the BakaSU edition 2.5.5, which passes the module check on MistOS 5.2 Stable 20261129, MistOS 5.1 Beta 20261025 and 11 Keosh builds
- Not compatible with AOSPA or PenguinOS; HyperOS / MIUI is not supported
- SUSFS hiding in real use and NoMount rules are not tested yet

Build: `CLANG_DIR=/path/to/clang/bin scripts/equinox/build-sukisu-nova.sh`

---

## Support Development

If you find **Equinox Kernel** useful and would like to support its continued development, donations are always appreciated but entirely optional.

<div align="center">

[![PayPal](https://img.shields.io/badge/PayPal-Support-003087?style=for-the-badge&logo=paypal&logoColor=white)](https://www.paypal.me/LF52406)
[![Patreon](https://img.shields.io/badge/Patreon-Support-FF424D?style=for-the-badge&logo=patreon&logoColor=white)](https://patreon.com/InfernalGT)
[![Boosty](https://img.shields.io/badge/Boosty-Support-F15F2C?style=for-the-badge&logo=boosty&logoColor=white)](https://boosty.to/infernalgt/donate)

</div>

---

## Support Nanairo

<div align="center">

[![Ko-fi](https://img.shields.io/badge/Ko--fi-Support-FF5E5B?style=for-the-badge&logo=kofi&logoColor=white)](https://ko-fi.com/nanairo8890)

</div>

---

## Credits

- [LF52406](https://github.com/LF52406): Equinox Kernel, the base of this edition
- [LineageOS](https://github.com/LineageOS/android_kernel_xiaomi_sm8450): kernel base used by Equinox
- [SukiSU Nova](https://github.com/SukiSU-Nova), based on [KernelSU](https://github.com/tiann/KernelSU) by tiann
- [SUSFS](https://gitlab.com/simonpunk/susfs4ksu) by simonpunk
- [NoMount](https://github.com/maxsteeel/nomount) by maxsteeel, with a fix by deref3046
- [DroidSpaces](https://github.com/ravindu644/Droidspaces-OSS) by ravindu644
- [AnyKernel3](https://github.com/osm0sis/AnyKernel3) by osm0sis
