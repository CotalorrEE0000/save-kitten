# 壳层与 PATH 自检

- 我实际用的壳和版本（pwsh / cmd / bash / zsh）：
  PowerShell 5.1.22621.4391

- 我从哪里打开的（Windows Terminal 标签页 / VS Code / 其他）：
  Windows Terminal, PowerShell tab

- 拆开的一条命令——程序 / 子命令 / 选项 / 参数：
  git (program) / commit (sub-command) / -m (option) / "submit(p0): finish 3-x3-shell-and-path" (one argument)

- 我给自己的工具建的目录：
  E:\GIT\3-x3

- 我往 PATH 里加了什么，改的是当前窗口还是所有窗口：
  使用export PATH="..."在PATH里加了 E:\GIT\3-x3 ，只改了当前窗口

- where.exe hello（或 command -v hello）的原样输出：
  E:\GIT\3-x3\hello.cmd

- 我的 hello：脚本 / 编译出的二进制 / 两个都有：
  两个都有

- 失败一（名字错）——错误原文，以及是哪一层在说：
  helo : 无法将“helo”项识别为 cmdlet、函数、脚本文件或可运行程序的名称。请检查名称的拼写，如果包括路径，请确保路径正确
，然后再试一次。
所在位置 行:1 字符: 1
+ helo shell
+ ~~~~
    + CategoryInfo          : ObjectNotFound: (helo:String) [], CommandNotFoundException
    + FullyQualifiedErrorId : CommandNotFoundException
	
	-- the shell said it

- 失败二（目录不在 PATH）——错误原文，以及是哪一层在说：
  hello : 无法将“hello”项识别为 cmdlet、函数、脚本文件或可运行程序的名称。请检查名称的拼写，如果包括路径，请确保路径正
确，然后再试一次。
所在位置 行:1 字符: 1
+ hello shell
+ ~~~~~
    + CategoryInfo          : ObjectNotFound: (hello:String) [], CommandNotFoundException
    + FullyQualifiedErrorId : CommandNotFoundException


Suggestion [3,General]: 找不到命令 hello，但它确实存在于当前位置。默认情况下，Windows PowerShell 不会从当前位置加载命令。如果信任此命令，请改为键入“.\hello”。有关详细信息，请参阅 "get-help about_Command_Precedence"。

-- the shell said it
- 失败三（扩展名不对）——错误原文，以及是哪一层在说：
  hello : 无法将“hello”项识别为 cmdlet、函数、脚本文件或可运行程序的名称。请检查名称的拼写，如果包括路径，请确保路径正
确，然后再试一次。
所在位置 行:1 字符: 1
+ hello shell
+ ~~~~
    + CategoryInfo          : ObjectNotFound: (hello:String) [], CommandNotFoundException
    + FullyQualifiedErrorId : CommandNotFoundException
	
-- the shell said it

- 当前窗口是否已提权，我怎么判断的：
  没授权，因为输入net session后输出了
发生系统错误 5。
拒绝访问。

- 本课程的提交信息格式：
  submit(提交的文件夹): 做了什么事情

- 真实社区里的写法，留作样例（不是这次要交的格式）：
  docs: add shell and PATH check

- 本次提交信息（按课程格式写自己的，不要照抄样例）：
  submit(p0): finish 3-x3-shell-and-path

- 这一页之前我以为……，现在我知道……：
  之前我以为命令只是敲出来的一个名字，现在我知道它是壳能在 PATH 里找到的一个文件，而且必须匹配正确的扩展名

- git status 里不是我写的条目（无，或写具体名字）：
  无

- 我按哪条规矩排除了什么（贴进合并请求描述）：
  按之前的规则排除了.gitignore, .idea/ .vscode/ 缓存、生成物、编辑器目录样例存档文 件，以及任何由程序生成出来的字节, submits/<handle>/ 以外的任何文件