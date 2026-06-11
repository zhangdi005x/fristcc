# 🎨 StatusLine Skill

自定义 Claude Code 底部状态栏显示内容。

## 📁 文件结构

```
statusline-skill/
├── SKILL.md                    # Claude Code 技能定义
├── README.md                   # 本说明文档
└── scripts/
    ├── set-statusline.sh       # Linux/Mac 配置脚本
    └── set-statusline.ps1      # Windows PowerShell 配置脚本
```

## 🚀 使用方法

### 方式一：Claude Code 自动触发

直接对 Claude Code 说：

```
把状态栏改成显示 git 分支的开发模式
我想在状态栏看到项目名称
状态栏用极简模式
```

### 方式二：命令行快速切换

#### Windows PowerShell
```powershell
# 查看可用模板
.\scripts\set-statusline.ps1 list

# 切换到开发模式（含 Git 分支）
.\scripts\set-statusline.ps1 dev

# 切换到极简模式
.\scripts\set-statusline.ps1 minimal

# 切换到详细模式
.\scripts\set-statusline.ps1 detailed
```

#### Linux/Mac
```bash
chmod +x scripts/set-statusline.sh

# 查看可用模板
./scripts/set-statusline.sh list

# 切换到开发模式
./scripts/set-statusline.sh dev
```

## 📋 预设模板

### 1. 极简模式 (minimal)
```
[Claude So] 45%
```
只显示模型简称和上下文使用率。

### 2. 默认模式 (default)
```
/path/to/project | Claude Sonnet 4 | Context: 45%
```
显示目录、模型名和上下文使用率。

### 3. 开发模式 (dev)
```
🌿 main | 📁 /path/to/project | 🤖 Claude Sonnet 4 | 📊 45%
```
包含 Git 分支信息，适合开发使用。

### 4. 详细模式 (detailed)
```
⏰ 14:30 | 📂 my-project | 🌿 main | 🤖 Claude Sonnet 4 | 📊 45% (150k left)
```
显示时间、项目名、Git 分支、模型、使用率和剩余 token。

### 5. 项目模式 (project)
```
📦 my-project | Sonnet 4 | 45%
```
突出显示项目名称。

## 🔧 自定义模板

### 可用变量

| 变量路径 | 说明 |
|----------|------|
| `.workspace.current_dir` | 当前工作目录 |
| `.workspace.project_name` | 项目名称 |
| `.model.display_name` | 模型显示名称 |
| `.context_window.used_percentage` | 上下文使用百分比 |
| `.context_window.remaining_tokens` | 剩余 token 数 |

### 创建自定义命令

```bash
input=$(cat)
# 使用 jq 提取变量
cwd=$(echo "$input" | jq -r '.workspace.current_dir')
model=$(echo "$input" | jq -r '.model.display_name')
used=$(echo "$input" | jq -r '.context_window.used_percentage // empty')

# 组合输出
echo "自定义格式: $cwd | $model | ${used}%"
```

### 手动修改配置

编辑 `~/.claude/settings.json`：

```json
{
  "statusLine": {
    "type": "command",
    "command": "你的命令"
  }
}
```

## ⚠️ 注意事项

- 修改后需要**重启 Claude Code** 或**新建会话**才能看到效果
- 确保系统已安装 `jq` 工具
- 状态栏输出会被截断到终端宽度
- 建议保持简洁，避免信息过载

## 🔍 故障排除

### 状态栏不显示
```bash
# 检查 jq 是否安装
which jq

# 检查配置文件格式
cat ~/.claude/settings.json | jq '.statusLine'
```

### 显示乱码
- 检查命令中的引号和转义字符
- 使用单引号包裹整个命令

### 变量为空
- 使用 `// empty` 提供默认值处理
- 某些变量在特定情况下可能为空

## 📝 更新日志

### v1.0.0 (2026-06-11)
- 初始版本
- 支持 5 种预设模板
- 支持 Windows/Linux/Mac
- 自动备份配置文件
