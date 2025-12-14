项目名称：图书管理系统（EasyX 版）

运行环境：
- Windows
- Visual Studio 或支持 EasyX 的编译环境
- 依赖：EasyX 图形库（graphics.h）

编译运行：
1. 用 VS 打开 `library.vcxproj`，选择 x64 Debug 或 Release 构建并运行；
2. 或在已安装 EasyX 的环境中编译 `main.cpp`、`database.cpp`。

程序使用：
- 主界面提供 10 个按钮：
  1) 管理员登录/退出：默认密码 `admin123`
  2) 添加图书（管理员）
  3) 显示图书
  4) 删除图书（管理员，标记删除）
  5) 添加读者（注册）
  6) 显示读者（可输入编号查看详情）
  7) 删除读者（管理员，标记删除）
  8) 借书（需要输入读者编号和图书编号）
  9) 还书（需要输入读者编号和图书编号）
  10) 退出系统

数据持久化：
- 程序启动时自动读取 `book.txt` 与 `reader.txt`；
- 退出程序时自动写回上述文件；
- 文件格式：
  - book.txt：每行 `id tag onshelf name`
  - reader.txt：每行 `id tag name borrowCount bookId...`

约束与规则：
- 每位读者最多借 `MAXBORROWED=5` 本书；
- 借书时须图书在架，读者未达上限；
- 还书需要该读者当前已借该书；
- 删除操作采取“标记删除”，已删除记录不再显示与参与业务。

目录结构：
- `database.h`：核心类声明
- `database.cpp`：类实现与文件读写
- `main.cpp`：EasyX 界面与交互
- `book.txt`、`reader.txt`：数据存储（运行时生成/更新）

