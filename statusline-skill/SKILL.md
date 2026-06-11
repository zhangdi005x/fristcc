---
name: statusline
description: 自定义 Claude Code 底部状态栏显示内容
trigger: 当用户要求修改、配置或自定义状态栏时触发
---

# StatusLine Skill

自定义 Claude Code 底部状态栏（statusline）的显示内容。

## 使用方式

用户可以通过自然语言描述想要的状态栏样式，例如：
- "把状态栏改成显示 git 分支和当前时间"
- "我想在状态栏看到项目名称和上下文使用率"
- "重置状态栏为默认样式"

## 可用变量

statusline 支持以下 JSON 输入变量（通过 stdin 传入）：

| 变量路径 | 说明 | 示例值 |
|----------|------|--------|
| `.workspace.current_dir` | 当前工作目录 | `/home/user/project` |
| `.workspace.project_name` | 项目名称 | `my-project` |
| `.model.display_name` | 模型显示名称 | `Claude Sonnet 4` |
| `.model.id` | 模型 ID | `claude-sonnet-4-20250514` |
| `.context_window.used_percentage` | 上下文使用百分比 | `45` |
| `.context_window.remaining_tokens` | 剩余 token 数 | `150000` |
| `.session.id` | 会话 ID | `abc123` |
| `.session.start_time` | 会话开始时间 | `2026-06-11T10:00:00Z` |

## 预设模板

### 模板 1：简洁模式（默认）
```bash
input=$(cat)
cwd=$(echo "$input" | jq -r '.workspace.current_dir')
model=$(echo "$input" | jq -r '.model.display_name')
used=$(echo "$input" | jq -r '.context_window.used_percentage // empty')
[ -n "$used" ] && echo "$cwd | $model | Context: ${used}%" || echo "$cwd | $model"
```

**显示效果：** `/path/to/project | Claude Sonnet 4 | Context: 45%`

### 模板 2：开发模式（含 Git）
```bash
input=$(cat)
cwd=$(echo "$input" | jq -r '.workspace.current_dir')
model=$(echo "$input" | jq -r '.model.display_name')
used=$(echo "$input" | jq -r '.context_window.used_percentage // empty')
branch=$(git -C "$cwd" branch --show-current 2>/dev/null || echo "no-git")
[ -n "$used" ] && echo "🌿 $branch | 📁 $cwd | 🤖 $model | 📊 ${used}%" || echo "🌿 $branch | 📁 $cwd | 🤖 $model"
```

**显示效果：** `🌿 main | 📁 /path/to/project | 🤖 Claude Sonnet 4 | 📊 45%`

### 模板 3：极简模式
```bash
input=$(cat)
used=$(echo "$input" | jq -r '.context_window.used_percentage // empty')
model=$(echo "$input" | jq -r '.model.display_name' | cut -c1-10)
echo "[$model] ${used}%"
```

**显示效果：** `[Claude So] 45%`

### 模板 4：详细模式
```bash
input=$(cat)
cwd=$(echo "$input" | jq -r '.workspace.current_dir')
basename=$(basename "$cwd")
model=$(echo "$input" | jq -r '.model.display_name')
used=$(echo "$input" | jq -r '.context_window.used_percentage // empty')
remaining=$(echo "$input" | jq -r '.context_window.remaining_tokens // empty')
branch=$(git -C "$cwd" branch --show-current 2>/dev/null || echo "-")
time=$(date +%H:%M)
echo "⏰ $time | 📂 $basename | 🌿 $branch | 🤖 $model | 📊 ${used}% (${remaining} left)"
```

**显示效果：** `⏰ 14:30 | 📂 my-project | 🌿 main | 🤖 Claude Sonnet 4 | 📊 45% (150k left)`

### 模板 5：项目模式
```bash
input=$(cat)
cwd=$(echo "$input" | jq -r '.workspace.current_dir')
project=$(echo "$input" | jq -r '.workspace.project_name // empty')
[ -z "$project" ] && project=$(basename "$cwd")
model=$(echo "$input" | jq -r '.model.display_name' | sed 's/Claude //' | cut -c1-8)
used=$(echo "$input" | jq -r '.context_window.used_percentage // empty')
echo "📦 $project | $model | ${used}%"
```

**显示效果：** `📦 my-project | Sonnet 4 | 45%`

## 配置命令

### 查看当前配置
```bash
cat ~/.claude/settings.json | jq '.statusLine'
```

### 设置 statusline

在 `~/.claude/settings.json` 中添加或修改 `statusLine` 字段：

```json
{
  "statusLine": {
    "type": "command",
    "command": "你的命令"
  }
}
```

### 使用 jq 修改配置
```bash
# 读取现有配置
settings=$(cat ~/.claude/settings.json)

# 更新 statusLine
echo "$settings" | jq '.statusLine = {
  "type": "command",
  "command": "input=$(cat); cwd=$(echo \"$input\" | jq -r \".workspace.current_dir\"); model=$(echo \"$input\" | jq -r \".model.display_name\"); used=$(echo \"$input\" | jq -r \".context_window.used_percentage // empty\"); [ -n \"$used\" ] && echo \"$cwd | $model | Context: ${used}%\" || echo \"$cwd | $model\""
}' > ~/.claude/settings.json.tmp && mv ~/.claude/settings.json.tmp ~/.claude/settings.json
```

## 执行流程

当用户请求修改状态栏时：

1. **解析用户需求** - 确定想要显示的信息
2. **选择或生成模板** - 根据需求选择预设模板或自定义
3. **生成命令** - 构建 statusline 命令
4. **更新配置** - 修改 `~/.claude/settings.json`
5. **验证结果** - 提示用户查看效果

## 注意事项

- 状态栏命令通过 stdin 接收 JSON 输入
- 命令输出会被截断到终端宽度
- 建议保持简洁，避免信息过载
- 修改后需要重启 Claude Code 或新建会话才能看到效果
- 确保系统已安装 `jq` 工具用于 JSON 解析

## 故障排除

### 状态栏不显示
- 检查 `~/.claude/settings.json` 格式是否正确
- 确认 `jq` 已安装：`which jq`

### 显示乱码
- 检查命令中的引号和转义字符
- 使用单引号包裹整个命令可避免转义问题

### 变量为空
- 某些变量可能在特定情况下为空
- 使用 `// empty` 提供默认值处理
