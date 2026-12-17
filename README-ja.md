# DeviceHubEnabler

[English](README.md)

脱獄済みの iOS 17.0〜26.x 実機で、Xcode の DeviceHub から画面表示（「View Screen」）とシステム音声の再生を使えるようにする rootless tweak です。Info と Settings は DeviceHub 標準の機能をそのまま使います。

![iOS 17.0 の iPhone 12 mini を DeviceHub で画面表示している様子](screenshots/devicehub-screen-viewing.png)

## 対応環境

| 項目 | 内容 |
| --- | --- |
| 対象 OS | iOS 17.0 以上、27.0 未満（17.0 以外の実機動作は未確認） |
| 脱獄環境 | rootless 脱獄、`mobilesubstrate`（実機では ElleKit が提供） |
| 動作確認済み環境 | iPhone 12 mini / iOS 17.0 (21A329)、Xcode・DeviceHub 27.2 (27B52)、DDI CoreDevice 651.32、Dopamine rootless / ElleKit 1.2 |

iOS 15 と iOS 16 は [Xcode 27.2 の実機サポート対象外](https://developer.apple.com/xcode/system-requirements/)であり、同梱 DDI の `dtremotedisplayd` と `CoreDeviceUtilities` も最小 OS バージョンが 17.0 のため対象外です。iOS 17 未満は[旧 `DeveloperDiskImage.dmg` を使う別の開発サービス経路](https://github.com/doronz88/pymobiledevice3/blob/master/docs/guides/cli-recipes.md)のため、この tweak の機能フラグ変更だけでは DeviceHub の画面共有を使えません。

## 仕組み

DeviceHubEnabler は Developer Disk Image (DDI) 側の画面共有デーモン `dtremotedisplayd` にだけ注入されます。起動時に現在の OS とロード済み DDI を確認し、条件を満たすときだけ `CoreDeviceUtilities` の 2 つの関数を hook します。

1. `MediaStreamSupportedFeatures.current` を差し替え、画面映像 `0x04`・システム音声出力 `0x08`・表示情報 `0x80` を示す `0x8c` (`140`) を返します。Swift 値の構築は DDI 自身の `init(rawValue:)` に委ね、DDI 側のレイアウトをそのまま使います。
2. `CurrentDevice.isCustomerRestricted` を差し替え、`false` を返します。

## インストールと使い方

Sileo か Zebra にリポジトリ `https://repo.yyyywaiwai.com/` を追加し、そこから DeviceHubEnabler をインストールします。

- 端末で [repo.yyyywaiwai.com](https://repo.yyyywaiwai.com/) を開き、「Sileo に追加」をタップします。Zebra を使う場合は、右の ▼ から「Zebra に追加」を選びます。
- または、Sileo か Zebra の「ソース」タブで「+」をタップし、`https://repo.yyyywaiwai.com/` を入力します。

rootless 用の `.deb` パッケージ（`com.yyyywaiwai.devicehubenabler_{version}_iphoneos-arm64.deb`）を端末へ転送し、`dpkg -i` でインストールすることもできます。

## 削除

端末でパッケージを削除し、同じ launchd サービスを再起動します。

```sh
dpkg -r com.yyyywaiwai.devicehubenabler
launchctl kickstart -k user/501/com.apple.coredevice.dtremotedisplayd
```

## ソースからのビルド

Theos 環境で次のようにビルドすると、`packages/com.yyyywaiwai.devicehubenabler_{version}_iphoneos-arm64.deb` が生成されます。

```sh
make clean
make package FINALPACKAGE=1
```

`v{version}` のタグを push すると、GitHub Actions がパッケージをビルドしてリリースに添付し、yyyywaiwai Repo に公開します。

使用する DDI に必要な Swift シンボルが `arm64` と `arm64e` の両方で揃っているかは、付属スクリプトで確認できます。

```sh
tests/check-ddi.sh /path/to/CoreDeviceUtilities
```

Xcode 27.2 に同梱された 2 種類の iOS DDI では、対象フレームワークの内容は同一でした。Xcode 27.0 の CoreDevice 642.16 でも同名の getter を使う[公開調査](https://lakr233.github.io/vphone-cli/research/Guest/devicehub_screen_viewing.html)がありますが、このパッケージの実機動作は Xcode 27.2 で確認しています。

## 参考

設計は [vphone の DeviceHubFix](https://github.com/Lakr233/vphone-cli/blob/main/VPhoneGuestComponents/DeviceHubFix/libdevicehubfix.c) の公開調査を参考にしています。

## ライセンス

このプロジェクトは [MIT License](LICENSE) のもとで公開されています。
