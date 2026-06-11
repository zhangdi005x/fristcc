# 🎯 StatusLine - 快速参考

## Claude Code 触发语句

```
把状态栏改成极简模式
状态栏显示 git 分支
我想在状态栏看到项目名
用详细模式显示状态栏
```

## 命令行快速切换

```powershell
# Windows
.\scripts\set-statusline.ps1 minimal   # 极简
.\scripts\set-statusline.ps1 default   # 默认
.\scripts\set-statusline.ps1 dev       # 开发（含Git）
.\scripts\set-statusline.ps1 detailed  # 详细
.\scripts\set-statusline.ps1 project   # 项目
```

```bash
# Linux/Mac
./scripts/set-statusline.sh <template>
```

## 模板速查

| 模板 | 效果 |
|------|------|
| `minimal` | `[Claude So] 45%` |
| `default` | `/path \| Claude Sonnet 4 \| Context: 45%` |
| `dev` | `🌿 main \| 📁 /path \| 🤖 model \| 📊 45%` |
| `detailed` | `⏰ 14:30 \| 📂 proj \| 🌿 main \| 🤖 model \| 📊 45%` |
| `project` | `📦 proj \| Sonnet 4 \| 45%` |

## 配置文件位置

```
~/.claude/settings.json
```

## 一句话总结

> 想改状态栏？发指令或跑脚本，选个模板就行 🎨
