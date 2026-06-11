# StatusLine 快速配置脚本 (Windows PowerShell)
# Usage: .\set-statusline.ps1 [template_name]

param(
    [Parameter(Position=0)]
    [ValidateSet("minimal", "default", "dev", "detailed", "project", "list")]
    [string]$Template = "list"
)

$SettingsFile = "$env:USERPROFILE\.claude\settings.json"
$BackupFile = "$env:USERPROFILE\.claude\settings.json.bak"

# 检查配置文件
if (-not (Test-Path $SettingsFile)) {
    Write-Host "❌ 未找到配置文件: $SettingsFile" -ForegroundColor Red
    exit 1
}

# 备份配置
Copy-Item $SettingsFile $BackupFile -Force

# 模板定义
$Templates = @{
    "minimal" = 'input=$(cat); used=$(echo "$input" | jq -r ".context_window.used_percentage // empty"); model=$(echo "$input" | jq -r ".model.display_name" | cut -c1-10); echo "[$model] ${used}%"'

    "default" = 'input=$(cat); cwd=$(echo "$input" | jq -r ".workspace.current_dir"); model=$(echo "$input" | jq -r ".model.display_name"); used=$(echo "$input" | jq -r ".context_window.used_percentage // empty"); [ -n "$used" ] && echo "$cwd | $model | Context: ${used}%" || echo "$cwd | $model"'

    "dev" = 'input=$(cat); cwd=$(echo "$input" | jq -r ".workspace.current_dir"); model=$(echo "$input" | jq -r ".model.display_name"); used=$(echo "$input" | jq -r ".context_window.used_percentage // empty"); branch=$(git -C "$cwd" branch --show-current 2>/dev/null || echo "no-git"); [ -n "$used" ] && echo "🌿 $branch | 📁 $cwd | 🤖 $model | 📊 ${used}%" || echo "🌿 $branch | 📁 $cwd | 🤖 $model"'

    "detailed" = 'input=$(cat); cwd=$(echo "$input" | jq -r ".workspace.current_dir"); basename=$(basename "$cwd"); model=$(echo "$input" | jq -r ".model.display_name"); used=$(echo "$input" | jq -r ".context_window.used_percentage // empty"); remaining=$(echo "$input" | jq -r ".context_window.remaining_tokens // empty"); branch=$(git -C "$cwd" branch --show-current 2>/dev/null || echo "-"); time=$(date +%H:%M); echo "⏰ $time | 📂 $basename | 🌿 $branch | 🤖 $model | 📊 ${used}% (${remaining} left)"'

    "project" = 'input=$(cat); cwd=$(echo "$input" | jq -r ".workspace.current_dir"); project=$(echo "$input" | jq -r ".workspace.project_name // empty"); [ -z "$project" ] && project=$(basename "$cwd"); model=$(echo "$input" | jq -r ".model.display_name" | sed "s/Claude //" | cut -c1-8); used=$(echo "$input" | jq -r ".context_window.used_percentage // empty"); echo "📦 $project | $model | ${used}%"'
}

function Show-Usage {
    Write-Host "🎨 StatusLine 配置工具" -ForegroundColor Cyan
    Write-Host "================================"
    Write-Host ""
    Write-Host "用法: .\set-statusline.ps1 <template>"
    Write-Host ""
    Write-Host "可用模板:"
    Write-Host "  minimal   - 极简模式: [模型] 使用率" -ForegroundColor Green
    Write-Host "  default   - 默认模式: 目录 | 模型 | 使用率" -ForegroundColor Green
    Write-Host "  dev       - 开发模式: 含 Git 分支" -ForegroundColor Green
    Write-Host "  detailed  - 详细模式: 含时间、剩余 token" -ForegroundColor Green
    Write-Host "  project   - 项目模式: 项目名称 | 模型 | 使用率" -ForegroundColor Green
    Write-Host ""
    Write-Host "示例:"
    Write-Host "  .\set-statusline.ps1 dev"
    Write-Host ""
    Write-Host "当前配置:"
    $current = (Get-Content $SettingsFile | ConvertFrom-Json).statusLine.command
    if ($current) {
        Write-Host "  $($current.Substring(0, [Math]::Min(80, $current.Length)))..." -ForegroundColor Yellow
    } else {
        Write-Host "  未设置" -ForegroundColor Yellow
    }
}

function Set-Template {
    param([string]$TemplateName)

    if (-not $Templates.ContainsKey($TemplateName)) {
        Write-Host "❌ 未知模板: $TemplateName" -ForegroundColor Red
        Show-Usage
        exit 1
    }

    $command = $Templates[$TemplateName]

    # 读取并更新配置
    $settings = Get-Content $SettingsFile | ConvertFrom-Json

    $settings.statusLine = @{
        type = "command"
        command = $command
    }

    $settings | ConvertTo-Json -Depth 10 | Set-Content $SettingsFile -Encoding UTF8

    Write-Host "✅ StatusLine 已更新为: $TemplateName" -ForegroundColor Green
    Write-Host ""
    Write-Host "新配置预览:"
    Write-Host "  $command"
    Write-Host ""
    Write-Host "💡 重启 Claude Code 或新建会话以查看效果" -ForegroundColor Yellow
}

# 主逻辑
switch ($Template) {
    "list" {
        Show-Usage
    }
    default {
        Set-Template $Template
    }
}
