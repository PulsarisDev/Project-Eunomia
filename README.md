# 北邮人小组作业
一个简单的To-Do List.

## 主要特点

1. 时间轴式设计
2. 事件强提醒功能
3. 课表同步功能
4. 随时间推移的重要性变化
5. Windows支持
   - 将来可以添加多平台支持

## 开发

### 模块与分工

| 模块         | 负责人      | 内容                                                         | 所需库                                  |
| ------------ | ----------- | ------------------------------------------------------------ | --------------------------------------- |
| UI           | 吴硕&杨超杰 | 用户界面与交互的设计与实现（主程序）                         | [Qt](https://www.qt.io)                 |
| 网络         | 王怡然      | 连接至北邮服务器抓取课表                                     | [libcpr](https://github.com/libcpr/cpr) |
| 存储         | 杨濛&刘逸达 | ToDo事件的存储格式以及数据库实现（后端核心）                 | [SQLite](https://sqlite.org)            |
| 操作系统交互 | 季宣儒      | 与Windows系统进行交互，包括推送通知、窗口震动、获取时间等细分模块 | Win32API                                |

- [文档](https://github.com/handsomexdd1024/bupt-cpp-program-design/wiki/)
- [Repo](https://github.com/handsomexdd1024/bupt-cpp-program-design/)

### 目录结构

- core: 程序内核 
- frontend: 前端代码
- pkg: 外部依赖
  - sqlite
- resources: 图片等资源
- winapi: api调用
- CMakeLists.txt: CMake 构建规则文档

### 代码规范

- 类名：大驼峰（首字母大写），如`class Course`
- 函数名：小驼峰（除首单词之外所有单词首字母大写），如`int addCourse()`
- 变量名：下划线分隔，如`int time_today`

