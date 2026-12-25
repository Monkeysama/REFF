# 更新日志

## v1.0.9 — 2026-12-25

- 修复面板保持打开时，插件点击已经生效但画面要等重新按 Home 才更新的问题。输入后的画面会自动恢复，不重复执行用户操作。
- 修复 WebView2 捕获帧的相邻代次颜色偏差导致有效画面被丢弃的问题，继续保持插件接口、Lua 通信和页面隔离不变。
- 旧版捕获中断、交互恢复、连续缩放和故障日志回归均已覆盖 WebView2 105 与 159。游戏内验证仍以用户实际运行结果为准。

### English

- Fixed a freeze where a plugin click took effect but the visible panel stayed stale until REFF was reopened. The frame is recovered while the panel remains open without replaying the input.
- Fixed adjacent viewport-generation color drift causing valid WebView2 frames to be discarded. Plugin APIs, Lua communication and page isolation remain unchanged.
- Capture interruption, interactive recovery, continuous scaling and failure-log regressions cover WebView2 105 and 159. In-game verification still depends on the user's actual game session.

## v1.0.8 — 2026-12-25

- REFF 现支持 **WebView2 Evergreen 稳定版 105 及以上**。独立宿主实测通过的最早版本为 **105.0.1343.25**。建议保持最新版，无需降级。104 及更早版本会在创建浏览器前停止，并在日志中提示更新。
- 修复旧版运行时下插件资源无法加载、高 DPI 下首帧超时及原生预览缩放错位的问题。保留插件页面隔离、`reff://` 资源地址、清单和 Lua/SDK 接口，现有插件无需迁移。
- 新增 [English README](https://github.com/Monkeysama/REFF/blob/v1.0.8/README.en.md)。系统要求仍为 Windows 10 22H2 或更高版本、REFramework 和 D3D12。WebView2 105 的验证在独立宿主中完成，尚未在游戏内验收。

### English

- REFF now supports **stable WebView2 Evergreen Runtime 105 and later**. The oldest build tested in the standalone host was **105.0.1343.25**. Keep your runtime up to date. On 104 or earlier, the host stops before browser creation and logs an update prompt.
- Fixed plugin resource loading, high-DPI startup and native preview scaling on older runtimes. Existing plugins keep their isolated pages, `reff://` URLs, manifests and Lua/SDK interfaces.
- See the [English installation guide](https://github.com/Monkeysama/REFF/blob/v1.0.8/README.en.md). Windows 10 22H2 or later, REFramework and D3D12 are still required. In-game verification on WebView2 105 is pending.

## v1.0.7 — 2026-12-16

- 修复面板打开时用 Alt-Tab 切回游戏，鼠标短暂被拉回屏幕中心的问题。游戏锁定鼠标时，光标会从切出前的位置继续移动。
- 改善长时间隐藏后重新打开面板时内容缩放异常的问题。重新打开面板或浏览器宿主重启时，REFF 会按当前窗口大小重新排版。
- 修复部分尺寸下面板内容少显示一行像素、导致整页发糊的问题。

## v1.0.6 — 2026-11-22

- 修复无边框和全屏模式下鼠标悬停、点击与画面位置不一致的问题。鼠标命中按网页的实际绘制区域换算。
- 修复无边框模式下大面板只能水平拖动的问题。面板可在实际画面与游戏边缘之间的空间内移动，保存的位置在重新打开时恢复。
- 《怪物猎人：荒野》已手动复测点击命中和无边框模式下的标题栏拖动。

## v1.0.5 — 2026-11-17

- 支持在插件页面按住鼠标中键拖动、双击，以及与左右键组合使用。面板隐藏或游戏失焦时，网页会收到松开事件。[PR #4](https://github.com/Monkeysama/REFF/pull/4)
- 游戏窗口按首次按下时的接收方配对后续输入。切回 RE4 时，已交给游戏的点击仍会把松开发给游戏。开启穿透时，游戏和网页都收到的按下也会向两端配对。[PR #5](https://github.com/Monkeysama/REFF/pull/5)
- 主页面和隔离插件页会取消可能卡住离屏界面的原生拖放，保留文本选择和编辑。开发模式会提示使用原生下拉框的插件改用页面内下拉组件。
- REFF 向协作面板公开输入占用状态，直到面板关闭且最后一个被拦截的按键松开。RE4 切回后的角色输入、光标恢复及 AVM/SKS 共存效果仍待游戏内验收。

## v1.0.4 — 2026-11-14

- 合入 [PR #6](https://github.com/Monkeysama/REFF/pull/6)：修复 WebView2 隐藏预热期间等待旧视口绘制确认，可能导致首次唤出面板延迟或需要再次切换的问题；隐藏期间保留最新待办尺寸，显示时重新请求并确认最新视口。
- 隐藏时取消旧的在途尺寸等待，恢复显示时不再依赖隐藏期间可能不会产生的绘制标记；显示控制接口失败仍按宿主错误处理。
- PR #6 作者报告此修复此前已在 Monster Hunter Rise（崛起）和 Monster Hunter Wilds（荒野）实测通过；这是作者提供的历史记录，不代表维护者对本次 1.0.4 二进制已完成游戏验收。
- 增加正式宿主的三轮空缓存冷启动/隐藏缩放恢复回归：每次只发送一次显示请求，以共享帧的实际尺寸、代次和绘制标记确认结果，不注入网页测试脚本，并接入发布流水线。
- 统一核心运行时、公共 UI、开发预览及官方示例源码版本为 1.0.4。D3D12、Windows 与 WebView2 Runtime 要求和既有插件接口不变；独立自检不能替代游戏验收。
- 本次版本聚焦首次显示/隐藏恢复，不包含尚未合并的 PR #4（中键转发）和 PR #5（RE4 输入配对、拖放及面板协作）。

## v1.0.3 — 2026-11-13

- 合入 [PR #3](https://github.com/Monkeysama/REFF/pull/3)：移除 WebView2 Evergreen Runtime ≥155.0.4283.62 的固定版本硬门槛，改为按实际接口可用性判断兼容性；运行时仍必须提供 REFF 所需的必需接口，不代表任意旧版本均受支持。
- 将 `ICoreWebView2Frame7` 的嵌套框架通知作为可选能力；缺少该接口时保留插件桥接、`frame-src 'none'` 和 manifest 导航校验，其他接口错误仍按失败处理。
- Windows 10 22H2（build 19045）或更新版本、系统共享的 WebView2 Evergreen 稳定版 Runtime 要求不变；不支持预览渠道，不随包分发或自动安装 Runtime。
- PR #3 作者报告已在 Windows 11 / Monster Hunter Rise（崛起）/ Runtime 135.0.3179.54 环境验证；这是作者提供的测试记录，不代表维护者或本次发布准备已完成游戏内验收，也不扩大为所有环境的兼容保证。独立浏览器、Lua 和 DX12 自检不能替代游戏验收。
- 统一运行时、公共 UI、开发预览及官方示例源码版本为 1.0.3，更新当前版本的下载和发布命令示例。

## v1.0.2 — 2026-11-04

- 默认打开/关闭快捷键改为 Home；已有保存的绑定（包括 F8）保留，重置设置后采用 Home。
- 修复插件切换后旧预览消息使新插件留白变透明的问题；隔离页面浏览上下文、清理旧投影请求，预览模式下留白也保持公共背景和配置透明度。

- 修复缩放期间原生预览暂停但网页透明孔仍暴露游戏的问题：过渡帧由原生合成器补临时底色，保持旧代次/旧修订不回调，匹配后恢复真实预览；私有 IPC/共享帧升为版本 3，DLL 与宿主须配对升级。子页布局、Shell 投影与原生授权修订须同帧确认；可选原生预览需更新 preview SDK（布局协议 2），普通旧插件不增加要求。

- 修复全局圆角导致有效原生预览被误判为空的问题：按每个槽位而非整个 iframe 判断裁剪，保留现有圆角、字号和模糊设置；增加无 selftest/脚本注入的正式宿主回归。

- 新增可选原生 DX12 预览槽与 C ABI v1：网页负责位置、滚动裁剪和前景控件，原生插件保留取景与纹理业务；预览位于网页下层，虚拟光标位于最上层。
- 新增文档身份、同帧修订和视口代次保护，提供者注销、脚本重置及设备重建采用 GPU fence 资源租约；新增 SDK、原生示例与独立 GPU/浏览器回归。DLL 与宿主须成对更新，普通插件接口不变。

- 恢复侧栏和顶部栏的半折叠状态，并提供独立于自动隐藏的设置：侧栏默认图标栏且常驻，顶部默认完整标题并自动隐藏；保留已有自动隐藏偏好。
- 移除顶部左侧冗余按钮，侧栏顶端统一使用箭头按钮；半折叠侧栏提供插件名称提示。
- 对齐侧栏品牌与版本号的文字基线，折叠按钮根据展开状态切换左右箭头。
- 中文界面半折叠侧栏使用插件当前显示名称的首字，英文界面保持原有缩写。
- 修复宿主握手与尺寸恢复并发时可能混合宽高和代次的竞态；F8 重开重新确认当前尺寸，宿主拒绝迟到或同代冲突的视口消息，避免必须手动缩放才恢复布局。

## v1.0.1 — 2026-11-03

- 公共 Shell 侧栏和顶部栏默认自动隐藏：鼠标靠近边缘时浮出，离开后只留提示符号，可独立固定显示。
- 新增插件容器留白设置（0–48 px，默认 24 px），支持逐插件设置和当前插件专属的 `ui.layout.get/set` 接口；`padding: null` 恢复跟随全局。已有显式留白配置保持不变。
- 默认开启上次插件记忆；重启恢复选页，已卸载插件自动回到设置。
- 标题拖动改为 Shell 上报真实区域，避免折叠按钮或插件正文被当作拖动区；改善窄窗口及放大文字时的设置布局。
- 左侧与顶部的隐藏提示统一使用方向箭头，保留悬停展开和键盘操作。
- 扁平化 `reff/` 分发目录，宿主和合并许可直接放在根目录，仅插件保留单独目录。
- 将官方 Shell、公共 UI、版本及依赖元数据内嵌到独立宿主 EXE，公共 `reff://shell/` 地址和插件接口保持不变。
- 核心包移除散落的官方网页、工具和说明文件，完整许可合并为一份外置文本；安装与诊断脚本保留在源码仓库，不随正式包分发。
- 保留第三方插件资源、用户设置和开发热刷新；直接修改官方磁盘 `reff/ui/` 的方式改为修改源码后重建宿主。

本轮界面与分发调整已在 Monster Hunter Wilds 人工测试通过。既有插件接口与设置保持兼容，新增留白接口需要 REFF 1.0.1。

## v1.0.0 — 2026-10-22

REFF — REFramework Web UI Runtime 首个正式版本。

### 运行时

- 浏览器后端迁移至 WebView2 Evergreen，共享系统 Runtime，移除 CEF 及旧原型运行路径。
- 保留游戏内窗口拖动、连续缩放、主题、语言、文字缩放、窗口位置记忆和设置持久化。
- 支持 Vue 3、React 与原生 HTML 插件，以及受控 Lua 方法调用、事件订阅和 Reset Scripts 恢复。
- 改善中文输入、焦点切换、剪贴板快捷键和键鼠穿透；修复录制快捷键时将 Ctrl 等修饰键单独保存的问题。
- 隔离页面的调用身份由原生宿主绑定，限制本地资源、插件权限和跨文档订阅；开发热重载默认关闭。

### 支持范围与分发

- 全部已接入 REFramework 的 RE Engine 游戏默认允许启用，未列入目录的游戏使用通用档案；当前要求 D3D12。
- 游戏状态仅记录“已经测试”或“未测试”，不作为启用限制。Monster Hunter Wilds、Monster Hunter Rise 已有人工测试记录，其余游戏未测试；这些记录不等于所有版本、设备和新二进制均已验证。
- 统一发布 `REFF-1.0.0.zip` 与 SHA-256 校验文件，停止提供实验包、预览版和示例插件发布包。
- 示例保留在 [`web/plugins`](web/plugins) 和 [`examples/lua`](examples/lua)，构建与同步说明见[示例源码文档](web/examples-dev/README.zh-CN.md)。
- 安装器支持完整性校验、事务备份、升级与恢复，保留用户设置、第三方插件和已有示例。
- 正式版本标签触发 GitHub Actions 构建、独立回归、归档校验和正式 Release 发布。

### 开发者迁移

- SDK 使用 `createHostTransport()`，替代已移除的 `createCefTransport()`；隔离页面使用 `createEmbeddedTransport()`。
- 框架、公共 UI 和示例版本统一为 `1.0.0`，示例 manifest 的 `reffApi` 更新为 `>=1.0.0 <2.0.0`。
- 需要 Windows 10 22H2（build 19045）或更新版本、WebView2 Evergreen 稳定版 Runtime ≥155.0.4283.62。系统 Runtime 不随包分发，REFF 不自动下载安装或提权。

### 验证

- 本地通过 28 项原生测试、真实 WebView2/Lua 桥接与行为回归、DX12 连续缩放及故障恢复测试。
- 本地通过安装与恢复、归档完整性与正式标签契约、三个示例源码独立构建和同步测试。
- 未将独立自检当作游戏验收；游戏帧率与输入延迟未测。D3D11 后端尚未实现。
