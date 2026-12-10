# ADR 0002：抽取 vision_core 共享库

- **状态**：已接受
- **日期**：2026-12-10
- **决策者**：futurefarer

## 背景

M1a 引入 Qt 后，`makeSyntheticImage` 同时出现在命令行程序 `hello_vision`
和 Qt 程序 `vision_station` 中。两份实现需要同步维护，违反 DRY，
且后续视觉处理逻辑会出现更多重复。

## 决策

1. 新建静态库 `vision_core`，存放可复用的视觉代码。
2. `vision_core` 以 PUBLIC 方式导出 include 目录和 OpenCV 依赖。
3. `hello_vision` 和 `vision_station` 都链接 `vision_core`。
4. 后续灰度、二值化、检测器逐步迁入 `vision_core`。

## 后果

- 正面：消除重复；两个程序共享同一份视觉逻辑；为测试和插件化打基础。
- 负面：构建多一个库目标；需要维护清晰的依赖边界。
提交：


git add CMakeLists.txt src/vision src/main.cpp src/ui/main_window.cpp docs/adr/0002-extract-vision-core.md
git commit -m "refactor: extract synthetic image into vision_core library"