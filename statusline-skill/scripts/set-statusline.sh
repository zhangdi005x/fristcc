#!/bin/bash
# StatusLine 快速配置脚本
# Usage: ./set-statusline.sh [template_name]

set -e

SETTINGS_FILE="$HOME/.claude/settings.json"
BACKUP_FILE="$HOME/.claude/settings.json.bak"

# 颜色
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
NC='\033[0m'

# 检查 jq
if ! command -v jq &> /dev/null; then
    echo "❌ 需要安装 jq 工具"
    echo "安装命令: conda install -y jq -c conda-forge"
    exit 1
fi

# 检查配置文件
if [ ! -f "$SETTINGS_FILE" ]; then
    echo "❌ 未找到配置文件: $SETTINGS_FILE"
    exit 1
fi

# 备份配置
cp "$SETTINGS_FILE" "$BACKUP_FILE"

# 模板定义
declare -A TEMPLATES

TEMPLATES[minimal]='input=$(cat); used=$(echo "$input" | jq -r ".context_window.used_percentage // empty"); model=$(echo "$input" | jq -r ".model.display_name" | cut -c1-10); echo "[$model] ${used}%"'

TEMPLATES[default]='input=$(cat); cwd=$(echo "$input" | jq -r ".workspace.current_dir"); model=$(echo "$input" | jq -r ".model.display_name"); used=$(echo "$input" | jq -r ".context_window.used_percentage // empty"); [ -n "$used" ] && echo "$cwd | $model | Context: ${used}%" || echo "$cwd | $model"'

TEMPLATES[dev]='input=$(cat); cwd=$(echo "$input" | jq -r ".workspace.current_dir"); model=$(echo "$input" | jq -r ".model.display_name"); used=$(echo "$input" | jq -r ".context_window.used_percentage // empty"); branch=$(git -C "$cwd" branch --show-current 2>/dev/null || echo "no-git"); [ -n "$used" ] && echo "🌿 $branch | 📁 $cwd | 🤖 $model | 📊 ${used}%" || echo "🌿 $branch | 📁 $cwd | 🤖 $model"'

TEMPLATES[detailed]='input=$(cat); cwd=$(echo "$input" | jq -r ".workspace.current_dir"); basename=$(basename "$cwd"); model=$(echo "$input" | jq -r ".model.display_name"); used=$(echo "$input" | jq -r ".context_window.used_percentage // empty"); remaining=$(echo "$input" | jq -r ".context_window.remaining_tokens // empty"); branch=$(git -C "$cwd" branch --show-current 2>/dev/null || echo "-"); time=$(date +%H:%M); echo "⏰ $time | 📂 $basename | 🌿 $branch | 🤖 $model | 📊 ${used}% (${remaining} left)"'

TEMPLATES[project]='input=$(cat); cwd=$(echo "$input" | jq -r ".workspace.current_dir"); project=$(echo "$input" | jq -r ".workspace.project_name // empty"); [ -z "$project" ] && project=$(basename "$cwd"); model=$(echo "$input" | jq -r ".model.display_name" | sed "s/Claude //" | cut -c1-8); used=$(echo "$input" | jq -r ".context_window.used_percentage // empty"); echo "📦 $project | $model | ${used}%"'

# 显示用法
show_usage() {
    echo -e "${BLUE}🎨 StatusLine 配置工具${NC}"
    echo "================================"
    echo ""
    echo "用法: $0 <template>"
    echo ""
    echo "可用模板:"
    echo -e "  ${GREEN}minimal${NC}   - 极简模式: [模型] 使用率"
    echo -e "  ${GREEN}default${NC}   - 默认模式: 目录 | 模型 | 使用率"
    echo -e "  ${GREEN}dev${NC}       - 开发模式: 含 Git 分支"
    echo -e "  ${GREEN}detailed${NC}  - 详细模式: 含时间、剩余 token"
    echo -e "  ${GREEN}project${NC}   - 项目模式: 项目名称 | 模型 | 使用率"
    echo ""
    echo "示例:"
    echo "  $0 dev"
    echo ""
    echo "当前配置:"
    jq -r '.statusLine.command // "未设置"' "$SETTINGS_FILE" 2>/dev/null | head -c 80
    echo "..."
}

# 设置模板
set_template() {
    local template_name=$1

    if [ -z "${TEMPLATES[$template_name]}" ]; then
        echo "❌ 未知模板: $template_name"
        show_usage
        exit 1
    fi

    local command="${TEMPLATES[$template_name]}"

    # 更新配置
    jq --arg cmd "$command" '.statusLine = {
        "type": "command",
        "command": $cmd
    }' "$SETTINGS_FILE" > "$SETTINGS_FILE.tmp" && mv "$SETTINGS_FILE.tmp" "$SETTINGS_FILE"

    echo -e "${GREEN}✅ StatusLine 已更新为: ${template_name}${NC}"
    echo ""
    echo "新配置预览:"
    echo "  $command"
    echo ""
    echo -e "${YELLOW}💡 重启 Claude Code 或新建会话以查看效果${NC}"
}

# 主逻辑
case "${1:-}" in
    "")
        show_usage
        ;;
    list)
        show_usage
        ;;
    *)
        set_template "$1"
        ;;
esac
