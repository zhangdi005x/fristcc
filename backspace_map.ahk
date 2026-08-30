; ============================================
; Backspace → 右Ctrl 键位映射
; 按右Ctrl = 输出Backspace（退格键）
; ============================================

#Requires AutoHotkey v2.0

; 将右Ctrl键映射为Backspace
RCtrl::Backspace

; 保留右Ctrl+其他键的组合（如果不需要可以删掉）
RCtrl & c::^c    ; 复制
RCtrl & v::^v    ; 粘贴
RCtrl & x::^x    ; 剪切
RCtrl & a::^a    ; 全选
RCtrl & z::^z    ; 撤销