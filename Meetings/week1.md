# 会议纪要-第一周

**项目内容**：桌面 To-Do List

**主要特点**：

1. 时间轴式设计
2. 事件强提醒功能
3. 课表同步功能
4. 随时间推移的重要性变化
5. Windows支持
   - 将来可以添加多平台支持

**开发平台**：

- 操作系统：Windows
- 语言：C++-MSVC
- 环境：Microsoft Visual Studio

~~小电动：感觉后端好像不怎么需要Windows平台开发，毕竟几乎只会用到sqlite~~

~~（我现在就是一个基本不打开Windows的状态，除了打游戏剩下的全在arch上干）~~

**模块与分工**：

| 模块         | 负责人      | 内容                                                         | 所需库                                                  |
| ------------ | ----------- | ------------------------------------------------------------ | ------------------------------------------------------- |
| UI           | 吴硕&杨超杰 | 用户界面与交互的设计与实现（主程序）                         | [Qt](https://www.qt.io)                                 |
| 网络         | 王怡然      | 连接至北邮服务器抓取课表                                     | [HTTPRequest](https://github.com/elnormous/HTTPRequest) |
| 存储         | 杨濛&刘逸达 | ToDo事件的存储格式以及数据库实现（后端核心）                 | [SQLite](https://sqlite.org)                            |
| 操作系统交互 | 季宣儒      | 与Windows系统进行交互，包括推送通知、窗口震动、获取时间等细分模块 | Win32API                                                |

**沟通方式**

接口文档：腾讯文档（

代码同步：[GitHub Repo](https://github.com/handsomexdd1024/bupt-cpp-program-design/)

- 注册GitHub账号
- 找小电动加入项目（给用户名）
- 下载安装[Git for Windows](https://git-scm.com/download/win)
- 以及，学习git原理、命令和一些基本的bash命令

## 接下来的任务

**学习git, github, 以及bash命令**

- git bash是一个类Linux Shell，内置了许多常用的linux shell命令，相当于一个linux环境。[MIT Missing Semester](https://missing-semester-cn.github.io/)也推荐使用git bash而不是powershell. ~~powershell什么垃圾东西~~

**读接口和库的文档，能够自己写几个demo，了解基本用法**

- 有可能会在引入库文件的环节出问题（
- 以及，尽快选定网络库。