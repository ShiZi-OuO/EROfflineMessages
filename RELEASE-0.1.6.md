# Offline Messages 0.1.6

- #3 reduces synchronous writes during message cleanup to address reported stutters.
- #4 corrects player position across streamed map boundaries. Preloading now selects up to 40 messages within 48 m and refreshes after 8 m of movement. Messages may appear closer than before. Protected entries can still fill the cache.
- Thanks to @masonpetrosky for both fixes. The snapshot is unchanged at 23,439 messages across 476 map IDs.

**No in-game testing for 0.1.6.** All five host tests and the full pack parser passed. Please report stutters or missing messages in GitHub Issues with the route, game version and steps to reproduce.

## Installation

Download EROfflineMessages-0.1.6-world-snapshot-23439.zip. Requires Windows x64, Steam App 1.17.2 / Regulation 1.17.3 (EXE 2.7.2.0) and [ME3 0.13.0](https://github.com/garyttierney/me3/releases/tag/v0.13.0). Offline only.

Exit the game normally. Extract into a fresh folder, keep Steam running and run Launch.cmd "C:\path\to\me3.exe" with your actual path. Use only one copy of the mod. To uninstall, exit normally and stop using this profile. Previous gameplay evidence in the source archive applies only to earlier builds.

## 中文

本版调整留言清理逻辑以减少卡顿，修正跨地图步行时的位置计算。现在每移动 8 米刷新一次，预载 48 米内最多 40 条留言。留言可能更晚出现，缓存被受保护对象占满时仍可能无法显示新留言。

仅限脱机。正常退出游戏，将正式 ZIP 解压到新目录，保持 Steam 运行，按上方命令指定实际的 me3.exe 路径。不要同时加载新旧版本。卸载时正常退出游戏并停用此配置即可。

5 项自动化测试及全量数据解析通过，未进行本版实机测试。遇到卡顿或留言缺失，请在 GitHub Issues 提供游戏版本、路线与复现步骤。
