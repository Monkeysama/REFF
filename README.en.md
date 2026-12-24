# REFF — REFramework Web UI Runtime

[简体中文](README.md) · **English**

REFF lets REFramework plugins build in-game interfaces with Vue, React or plain HTML. Plugins can keep their native UI or open a page in REFF. The original REFramework menu and features stay available.

## Requirements

| Component | REFF v1.0.8 |
| --- | --- |
| Windows | Windows 10 22H2 (build 19045) or later, x64 |
| WebView2 | **Microsoft WebView2 Evergreen Runtime 105 or later**, stable channel |
| Game | An RE Engine game running in **Direct3D 12** with [REFramework](https://github.com/praydog/REFramework) installed |

Keep WebView2 up to date. There is no need to downgrade to 105. The oldest build that passed standalone host tests was **105.0.1343.25**. Earlier 105 builds have not been verified. REFF stops on 104 and earlier because it needs custom URL scheme support for `reff://`.

One package covers all REFramework targets. REFF uses a generic profile for unlisted games. Direct3D 11 rendering is unsupported.

| Game | In-game test history |
| --- | --- |
| Monster Hunter Wilds | Tested |
| Monster Hunter Rise | Tested |
| Other RE Engine games | Untested |

These records cover earlier game tests. Verification of v1.0.8 on WebView2 105 used the standalone host. In-game verification on 105 is pending.

## Install or update

1. Install the [REFramework build for your game](https://github.com/praydog/REFramework) and close the game.
2. Download **`REFF-1.0.8.zip`** from [GitHub Releases](https://github.com/Monkeysama/REFF/releases/tag/v1.0.8).
3. Extract the archive into the game folder next to the game executable. Merge the `reframework` folders and replace the existing REFF files when prompted. Update the DLL and the web host together.
4. Start the game, close the native REFramework menu and press **Home** to open REFF. Press **Home** or **Esc** to close it. Upgrades preserve your saved hotkey.

REFF uses the shared WebView2 installation on your PC. If the panel does not open, check `runtime` and `minimumRuntime` in `reframework/data/REFF/log/webview2/summary.json`. If WebView2 is missing or too old, install or update the [Evergreen Runtime from Microsoft](https://developer.microsoft.com/microsoft-edge/webview2/).

## Workspace

The sidebar starts in icon mode. Use the arrow at the top to expand it. Move to the top edge to reveal the title bar. Drag an empty area of the title bar to move the panel.

Under **REFF Settings → Workspace**, you can collapse or auto-hide each bar independently. Set the space around plugin content globally or per plugin, from 0 to 48 px. The default is 24 px.

**General → Remember last opened plugin** is on by default. REFF opens Settings if that plugin has been removed or if you turn this option off. Reset Scripts preserves your layout and navigation preferences.

## Files

Paths are relative to the game folder.

| Path | Purpose |
| --- | --- |
| `reframework/plugins/REFF.dll` | Native REFramework plugin |
| `reframework/reff/reff-webview2-host.exe` | Separate web host with the built-in shell and shared UI |
| `reframework/reff/plugins/<plugin-id>/` | Plugin manifest and local web assets |
| `reframework/data/REFF/settings.json` | User settings |
| `reframework/data/REFF/cache/webview2/` | Browser cache. Close the game before clearing it. |
| `reframework/data/REFF/log/` | Diagnostics |
| `reframework/data/REFF/backups/` | Installer backups |

## Plugin development

Provide a `manifest.json` in your plugin folder and register the plugin from Lua in `reframework/autorun/`. Choose a schema-based component or an isolated page. Declare the methods and events your UI uses to communicate with Lua. REFF loads local resources in the game without opening a desktop browser window.

Existing plugins can keep their manifests, Lua registration, SDK calls and `reff://shell/shared/` URLs. To support the full runtime range, test your compiled JavaScript, CSS and browser APIs on Chromium 105. If your plugin needs newer browser features, document its own minimum version.

See the [Vue](web/plugins/example.vue), [React](web/plugins/example.react) and [plain HTML](web/plugins/example.html) examples. The core ZIP ships without sample plugins.

For bilingual names, include these fields in your manifest. If a translation is missing, REFF falls back to English and then to `name`.

```json
{
  "name": "Interaction Example",
  "author": "Plugin Author",
  "localizedName": {
    "zh-CN": "Vue 3 接入示例",
    "en-US": "Vue 3 Integration Example"
  }
}
```

## Further reading

See the [changelog](CHANGELOG.md) for release notes. The following guides are in Chinese.

- [Troubleshooting](docs/troubleshooting.zh-CN.md)
- [Build from source](docs/build.zh-CN.md)
- [Plugin development](docs/plugin-development.zh-CN.md)
- [Runtime architecture](docs/architecture.zh-CN.md)
- [Game and WebView2 compatibility](docs/compatibility.zh-CN.md)

## License

REFF is licensed under the [MIT License](LICENSE). See `reframework/reff/THIRD-PARTY-NOTICES.txt` in the package for third-party licenses and notices. Microsoft distributes the Evergreen Runtime separately.
