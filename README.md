# DeviceHubEnabler

[日本語](README-ja.md)

A rootless tweak that enables screen viewing ("View Screen") and system-audio output in Xcode's DeviceHub on jailbroken iOS 17.0–26.x devices. Info and Settings continue to use DeviceHub's standard built-in functionality.

![DeviceHub screen viewing on iPhone 12 mini running iOS 17.0](screenshots/devicehub-screen-viewing.png)

## Requirements

| Item | Details |
| --- | --- |
| Supported OS | iOS 17.0 or later, below 27.0 (on-device behavior outside iOS 17.0 is unverified) |
| Jailbreak environment | Rootless jailbreak providing `mobilesubstrate` (provided by ElleKit on-device) |
| Verified setup | iPhone 12 mini / iOS 17.0 (21A329), Xcode and DeviceHub 27.2 (27B52), DDI CoreDevice 651.32, Dopamine rootless / ElleKit 1.2 |

iOS 15 and iOS 16 are [outside Xcode 27.2's supported device range](https://developer.apple.com/xcode/system-requirements/), and the bundled DDI binaries (`dtremotedisplayd` and `CoreDeviceUtilities`) have a minimum OS version of 17.0. Versions below iOS 17 use the [legacy `DeveloperDiskImage.dmg` developer service path](https://github.com/doronz88/pymobiledevice3/blob/master/docs/guides/cli-recipes.md), so changing feature flags with this tweak cannot enable DeviceHub screen viewing there.

## How It Works

DeviceHubEnabler injects only into `dtremotedisplayd`, the screen-viewing daemon inside the Developer Disk Image (DDI). When the daemon starts, the tweak checks the current OS version and the loaded DDI, then hooks two functions in `CoreDeviceUtilities` only when all requirements are met:

1. Replaces `MediaStreamSupportedFeatures.current` to return `0x8c` (`140`: primary mirrored video `0x04`, system-audio output `0x08`, and display information `0x80`). It constructs the Swift value via the DDI's own `init(rawValue:)` initializer so it uses the DDI's layout directly.
2. Replaces `CurrentDevice.isCustomerRestricted` to return `false`.

If the OS major version is outside `17`–`26` or a DDI update removes or renames any required Swift symbol, no hooks are installed and default behavior is preserved.

## Installation and Usage

Add the repository `https://repo.yyyywaiwai.com/` to Sileo or Zebra and install DeviceHubEnabler from it:

- On the device, open [repo.yyyywaiwai.com](https://repo.yyyywaiwai.com/) and tap **Add to Sileo**. For Zebra, choose **Add to Zebra** from the ▼ next to it.
- Or open the Sources tab in Sileo or Zebra, tap **+** and enter `https://repo.yyyywaiwai.com/`.

You can also transfer the rootless `.deb` package (`com.yyyywaiwai.devicehubenabler_{version}_iphoneos-arm64.deb`) to your device and install it with `dpkg -i`.

## Removal

Remove the package on the device and restart the same launchd service:

```sh
dpkg -r com.yyyywaiwai.devicehubenabler
launchctl kickstart -k user/501/com.apple.coredevice.dtremotedisplayd
```

## Building from Source

With Theos installed, build the package to generate `packages/com.yyyywaiwai.devicehubenabler_{version}_iphoneos-arm64.deb`:

```sh
make clean
make package FINALPACKAGE=1
```

Pushing a tag `v{version}` makes GitHub Actions build the package, attach it to the release, and publish it to yyyywaiwai Repo.

You can verify that your DDI contains the required Swift symbols for both `arm64` and `arm64e` using the included script:

```sh
tests/check-ddi.sh /path/to/CoreDeviceUtilities
```

Both iOS DDIs bundled with Xcode 27.2 contained identical target frameworks. [Public research](https://lakr233.github.io/vphone-cli/research/Guest/devicehub_screen_viewing.html) also reports the same getter name in Xcode 27.0's CoreDevice 642.16, though on-device testing of this package was performed on Xcode 27.2.

## Credits

The design is based on public research from [vphone's DeviceHubFix](https://github.com/Lakr233/vphone-cli/blob/main/VPhoneGuestComponents/DeviceHubFix/libdevicehubfix.c).

## License

This project is licensed under the [MIT License](LICENSE).
