# -*- coding: utf-8 -*-
from pptx import Presentation
from pptx.util import Inches, Pt, Emu, Cm
from pptx.dml.color import RGBColor
from pptx.enum.text import PP_ALIGN, MSO_ANCHOR
from pptx.enum.shapes import MSO_SHAPE
import sys

sys.stdout.reconfigure(encoding='utf-8')

# 颜色定义
DARK_BLUE = RGBColor(0x1A, 0x3A, 0x5C)
MEDIUM_BLUE = RGBColor(0x2D, 0x5F, 0x8A)
LIGHT_BLUE = RGBColor(0xE8, 0xF4, 0xFD)
GOLD = RGBColor(0xD4, 0xA8, 0x4B)
WHITE = RGBColor(0xFF, 0xFF, 0xFF)
GRAY = RGBColor(0x8F, 0xA8, 0xBE)
DARK_GRAY = RGBColor(0x5A, 0x6B, 0x7D)

prs = Presentation()
prs.slide_width = Inches(13.333)
prs.slide_height = Inches(7.5)

def add_shape(slide, left, top, width, height, fill_color=None, line_color=None):
    shape = slide.shapes.add_shape(MSO_SHAPE.ROUNDED_RECTANGLE, left, top, width, height)
    if fill_color:
        shape.fill.solid()
        shape.fill.fore_color.rgb = fill_color
    if line_color:
        shape.line.color.rgb = line_color
    else:
        shape.line.fill.background()
    return shape

def add_text(slide, left, top, width, height, text, font_size=12, color=DARK_BLUE, bold=False, align=PP_ALIGN.LEFT):
    txBox = slide.shapes.add_textbox(left, top, width, height)
    tf = txBox.text_frame
    tf.word_wrap = True
    p = tf.paragraphs[0]
    p.text = text
    p.font.size = Pt(font_size)
    p.font.color.rgb = color
    p.font.bold = bold
    p.alignment = align
    return txBox

def add_multiline_text(slide, left, top, width, height, lines, font_size=12, color=DARK_BLUE, line_spacing=1.2):
    txBox = slide.shapes.add_textbox(left, top, width, height)
    tf = txBox.text_frame
    tf.word_wrap = True

    for i, line in enumerate(lines):
        if i == 0:
            p = tf.paragraphs[0]
        else:
            p = tf.add_paragraph()
        p.text = line
        p.font.size = Pt(font_size)
        p.font.color.rgb = color
        p.space_after = Pt(font_size * 0.3)

    return txBox

# ==================== 第1张：封面 ====================
slide1 = prs.slides.add_slide(prs.slide_layouts[6])  # 空白布局

# 背景色
background = slide1.background
fill = background.fill
fill.solid()
fill.fore_color.rgb = DARK_BLUE

# 左侧装饰条
add_shape(slide1, Inches(0), Inches(0), Inches(0.3), Inches(7.5), fill_color=GOLD)

# 顶部标签
add_shape(slide1, Inches(1.5), Inches(1.2), Inches(3), Inches(0.5), fill_color=GOLD)
add_text(slide1, Inches(1.5), Inches(1.2), Inches(3), Inches(0.5),
         "2026年研究生电子设计竞赛", font_size=14, color=DARK_BLUE, bold=True, align=PP_ALIGN.CENTER)

# 主标题
add_text(slide1, Inches(1.5), Inches(2.2), Inches(10), Inches(1.5),
         "基于GD32的PPG与ECG融合\n无创血糖检测系统设计",
         font_size=36, color=WHITE, bold=True)

# 分隔线
add_shape(slide1, Inches(1.5), Inches(4), Inches(2), Inches(0.05), fill_color=GOLD)

# 队伍信息
add_text(slide1, Inches(1.5), Inches(4.3), Inches(5), Inches(0.5),
         "参赛队伍：光影心迹队", font_size=18, color=LIGHT_BLUE)

add_multiline_text(slide1, Inches(1.5), Inches(5), Inches(8), Inches(1.5),
                   ["参赛人员：张祥超、王资博、吴子贤",
                    "指导教师：李超 教授",
                    "成都信息工程大学 · 电子工程学院"],
                   font_size=14, color=GRAY)

# 右侧装饰形状
add_shape(slide1, Inches(10), Inches(1), Inches(2.5), Inches(5.5), fill_color=MEDIUM_BLUE)
add_text(slide1, Inches(10.2), Inches(1.5), Inches(2), Inches(4.5),
         "医疗电子\n智能穿戴\n国产芯片\nGD32F303",
         font_size=16, color=WHITE, align=PP_ALIGN.CENTER)

# ==================== 第2张：系统架构 ====================
slide2 = prs.slides.add_slide(prs.slide_layouts[6])

background = slide2.background
fill = background.fill
fill.solid()
fill.fore_color.rgb = RGBColor(0xF5, 0xF8, 0xFB)

# 左侧边栏
add_shape(slide2, Inches(0), Inches(0), Inches(2.5), Inches(7.5), fill_color=DARK_BLUE)
add_text(slide2, Inches(0.3), Inches(0.5), Inches(2), Inches(0.4),
         "CHAPTER 01", font_size=11, color=GOLD, bold=True)
add_text(slide2, Inches(0.3), Inches(1), Inches(2), Inches(0.8),
         "系统总体框图", font_size=22, color=WHITE, bold=True)

# 标题
add_text(slide2, Inches(3), Inches(0.3), Inches(10), Inches(0.6),
         "系统架构设计", font_size=24, color=DARK_BLUE, bold=True)

# 边缘采集层
layer1 = add_shape(slide2, Inches(3), Inches(1.2), Inches(9.5), Inches(2.2),
                   fill_color=WHITE, line_color=MEDIUM_BLUE)

add_text(slide2, Inches(3.2), Inches(1.3), Inches(3), Inches(0.4),
         "边缘硬件采集层", font_size=14, color=DARK_BLUE, bold=True)

# 采集层模块
modules1 = [
    ("GD32F303CBT6\n主控制器", 3.5, 1.9),
    ("MAX30102\n光学PPG传感器", 6.5, 1.9),
    ("ADS1292\nECG模拟前端", 9.5, 1.9),
]

for name, x, y in modules1:
    add_shape(slide2, Inches(x), Inches(y), Inches(2.2), Inches(1.2), fill_color=LIGHT_BLUE)
    add_text(slide2, Inches(x), Inches(y+0.2), Inches(2.2), Inches(0.8),
             name, font_size=11, color=DARK_BLUE, align=PP_ALIGN.CENTER)

# 箭头
add_text(slide2, Inches(5.7), Inches(2.2), Inches(0.8), Inches(0.5),
         "I2C", font_size=10, color=GOLD, bold=True, align=PP_ALIGN.CENTER)
add_text(slide2, Inches(8.7), Inches(2.2), Inches(0.8), Inches(0.5),
         "SPI", font_size=10, color=GOLD, bold=True, align=PP_ALIGN.CENTER)

# 通信层
add_shape(slide2, Inches(3), Inches(3.6), Inches(9.5), Inches(0.6), fill_color=GOLD)
add_text(slide2, Inches(3), Inches(3.6), Inches(9.5), Inches(0.6),
         "USART1 全双工通信 · 115200bps · 动态帧封装",
         font_size=12, color=DARK_BLUE, bold=True, align=PP_ALIGN.CENTER)

# 上位机预测层
layer2 = add_shape(slide2, Inches(3), Inches(4.5), Inches(9.5), Inches(2.5),
                   fill_color=WHITE, line_color=MEDIUM_BLUE)

add_text(slide2, Inches(3.2), Inches(4.6), Inches(3), Inches(0.4),
         "上位机预测层", font_size=14, color=DARK_BLUE, bold=True)

modules2 = [
    ("信号预处理\n滤波、去噪", 3.5, 5.3),
    ("特征工程\n50维特征提取", 6.5, 5.3),
    ("ResNet34-1D\n血糖预测", 9.5, 5.3),
]

for name, x, y in modules2:
    add_shape(slide2, Inches(x), Inches(y), Inches(2.2), Inches(1.2), fill_color=LIGHT_BLUE)
    add_text(slide2, Inches(x), Inches(y+0.2), Inches(2.2), Inches(0.8),
             name, font_size=11, color=DARK_BLUE, align=PP_ALIGN.CENTER)

# 箭头
add_text(slide2, Inches(5.7), Inches(5.6), Inches(0.8), Inches(0.5),
         "→", font_size=16, color=GOLD, bold=True, align=PP_ALIGN.CENTER)
add_text(slide2, Inches(8.7), Inches(5.6), Inches(0.8), Inches(0.5),
         "→", font_size=16, color=GOLD, bold=True, align=PP_ALIGN.CENTER)

# ==================== 第3张：创新点 ====================
slide3 = prs.slides.add_slide(prs.slide_layouts[6])

background = slide3.background
fill = background.fill
fill.solid()
fill.fore_color.rgb = DARK_BLUE

# 左侧边栏
add_shape(slide3, Inches(0), Inches(0), Inches(2.5), Inches(7.5), fill_color=RGBColor(0x15, 0x30, 0x4D))
add_text(slide3, Inches(0.3), Inches(0.5), Inches(2), Inches(0.4),
         "CHAPTER 02", font_size=11, color=GOLD, bold=True)
add_text(slide3, Inches(0.3), Inches(1), Inches(2), Inches(0.8),
         "技术创新点", font_size=22, color=WHITE, bold=True)

# 标题
add_text(slide3, Inches(3), Inches(0.3), Inches(10), Inches(0.6),
         "核心创新设计", font_size=24, color=WHITE, bold=True)

innovations = [
    ("01", "无创血糖检测设计",
     "基于PPG与ECG双模态融合，实现无创、连续、动态血糖监测，避免传统有创检测的痛苦和感染风险"),
    ("02", "心电-脉搏波跨模态相位同步特征",
     "引入相位锁定值(PLV)量化心血管与血糖调节的非线性耦合强度，通过Hilbert变换提取瞬时相位"),
    ("03", "纯软件多传感器同步对齐方法",
     "以500Hz ECG硬件中断为全局时基，通过状态机和动态计数实现100Hz PPG精确同步，精度±1μs"),
    ("04", "拓扑感知的一维深度残差回归预测算法",
     "改进ResNet34-1D网络，多尺度感知卷积核提取特征，残差连接解决梯度消失，R²达0.80"),
]

for i, (num, title, desc) in enumerate(innovations):
    y = 1.3 + i * 1.5

    # 编号圆圈
    circle = slide3.shapes.add_shape(MSO_SHAPE.OVAL, Inches(3), Inches(y), Inches(0.6), Inches(0.6))
    circle.fill.solid()
    circle.fill.fore_color.rgb = GOLD
    circle.line.fill.background()

    add_text(slide3, Inches(3), Inches(y), Inches(0.6), Inches(0.6),
             num, font_size=16, color=DARK_BLUE, bold=True, align=PP_ALIGN.CENTER)

    # 标题
    add_text(slide3, Inches(3.8), Inches(y), Inches(8), Inches(0.4),
             title, font_size=16, color=GOLD, bold=True)

    # 描述
    add_text(slide3, Inches(3.8), Inches(y+0.4), Inches(8.5), Inches(0.8),
             desc, font_size=11, color=GRAY)

# ==================== 第4张：硬件设计 ====================
slide4 = prs.slides.add_slide(prs.slide_layouts[6])

background = slide4.background
fill = background.fill
fill.solid()
fill.fore_color.rgb = RGBColor(0xF5, 0xF8, 0xFB)

# 左侧边栏
add_shape(slide4, Inches(0), Inches(0), Inches(2.5), Inches(7.5), fill_color=DARK_BLUE)
add_text(slide4, Inches(0.3), Inches(0.5), Inches(2), Inches(0.4),
         "CHAPTER 03", font_size=11, color=GOLD, bold=True)
add_text(slide4, Inches(0.3), Inches(1), Inches(2), Inches(0.8),
         "硬件电路设计", font_size=22, color=WHITE, bold=True)

# 标题
add_text(slide4, Inches(3), Inches(0.3), Inches(10), Inches(0.6),
         "硬件模块设计", font_size=24, color=DARK_BLUE, bold=True)

# 硬件卡片
hw_modules = [
    ("主控模块", ["GD32F303CBT6 ARM Cortex-M4", "主频120MHz，内置FPU", "外部中断微秒级同步", "硬件I2C + SPI双总线"]),
    ("ECG采集模块", ["ADS1292 24位医疗级前端", "500Hz SPI高速采样", "DRDY中断全局时基", "Ag/AgCl医疗级电极"]),
    ("PPG采集模块", ["MAX30102光学传感器", "100Hz I2C双通道采集", "1.8V低噪声模拟供电", "FIFO阈值中断通知"]),
    ("电源与通信", ["Type-C USB-5V供电", "多级LDO稳压设计", "独立模拟电源PPG3.3V", "CH340X USB转串口"]),
]

positions = [(3, 1.2), (8, 1.2), (3, 4.2), (8, 4.2)]

for (title, specs), (x, y) in zip(hw_modules, positions):
    # 卡片背景
    add_shape(slide4, Inches(x), Inches(y), Inches(4.5), Inches(2.6), fill_color=WHITE)

    # 顶部色条
    add_shape(slide4, Inches(x), Inches(y), Inches(4.5), Inches(0.08), fill_color=MEDIUM_BLUE)

    # 标题
    add_text(slide4, Inches(x+0.2), Inches(y+0.2), Inches(4), Inches(0.4),
             title, font_size=14, color=DARK_BLUE, bold=True)

    # 规格列表
    for j, spec in enumerate(specs):
        add_text(slide4, Inches(x+0.3), Inches(y+0.7+j*0.4), Inches(4), Inches(0.35),
                 f"• {spec}", font_size=10, color=DARK_GRAY)

# ==================== 第5张：测试结果 ====================
slide5 = prs.slides.add_slide(prs.slide_layouts[6])

background = slide5.background
fill = background.fill
fill.solid()
fill.fore_color.rgb = RGBColor(0xF5, 0xF8, 0xFB)

# 左侧边栏
add_shape(slide5, Inches(0), Inches(0), Inches(2.5), Inches(7.5), fill_color=DARK_BLUE)
add_text(slide5, Inches(0.3), Inches(0.5), Inches(2), Inches(0.4),
         "CHAPTER 04", font_size=11, color=GOLD, bold=True)
add_text(slide5, Inches(0.3), Inches(1), Inches(2), Inches(0.8),
         "测试验证结果", font_size=22, color=WHITE, bold=True)

# 标题
add_text(slide5, Inches(3), Inches(0.3), Inches(10), Inches(0.6),
         "性能指标与临床验证", font_size=24, color=DARK_BLUE, bold=True)

# 指标卡片
metrics = [
    ("MAE", "1.10", "mmol/L", "平均绝对误差"),
    ("RMSE", "1.47", "mmol/L", "均方根误差"),
    ("R²", "0.80", "", "决定系数"),
    ("盲测MAE", "0.58", "mmol/L", "5人验证"),
]

for i, (label, value, unit, desc) in enumerate(metrics):
    x = 3 + i * 2.6

    # 卡片
    add_shape(slide5, Inches(x), Inches(1.2), Inches(2.2), Inches(2), fill_color=WHITE)

    # 标签
    add_text(slide5, Inches(x), Inches(1.3), Inches(2.2), Inches(0.4),
             label, font_size=12, color=DARK_GRAY, align=PP_ALIGN.CENTER)

    # 数值
    add_text(slide5, Inches(x), Inches(1.8), Inches(2.2), Inches(0.8),
             value, font_size=32, color=DARK_BLUE, bold=True, align=PP_ALIGN.CENTER)

    # 单位
    if unit:
        add_text(slide5, Inches(x), Inches(2.6), Inches(2.2), Inches(0.3),
                 unit, font_size=10, color=MEDIUM_BLUE, align=PP_ALIGN.CENTER)

    # 描述
    add_text(slide5, Inches(x), Inches(2.9), Inches(2.2), Inches(0.3),
             desc, font_size=9, color=GRAY, align=PP_ALIGN.CENTER)

# CEG分析
add_shape(slide5, Inches(3), Inches(3.6), Inches(9.5), Inches(3.2), fill_color=WHITE)
add_text(slide5, Inches(3.2), Inches(3.7), Inches(9), Inches(0.5),
         "Clarke误差网格分析 (CEG)", font_size=16, color=DARK_BLUE, bold=True, align=PP_ALIGN.CENTER)

# CEG进度条模拟
add_shape(slide5, Inches(4), Inches(4.5), Inches(7.5), Inches(0.8), fill_color=LIGHT_BLUE)
add_shape(slide5, Inches(4), Inches(4.5), Inches(5.6), Inches(0.8), fill_color=RGBColor(0x27, 0xAE, 0x60))
add_text(slide5, Inches(4), Inches(4.5), Inches(5.6), Inches(0.8),
         "A区 75%", font_size=12, color=WHITE, bold=True, align=PP_ALIGN.CENTER)

add_shape(slide5, Inches(9.6), Inches(4.5), Inches(1.5), Inches(0.8), fill_color=RGBColor(0x2E, 0xCC, 0x71))
add_text(slide5, Inches(9.6), Inches(4.5), Inches(1.5), Inches(0.8),
         "B区 20.4%", font_size=10, color=WHITE, bold=True, align=PP_ALIGN.CENTER)

# 图例
add_text(slide5, Inches(4), Inches(5.5), Inches(4), Inches(0.4),
         "✓ A+B临床可接受区: 95.4%", font_size=12, color=RGBColor(0x27, 0xAE, 0x60), bold=True)

add_text(slide5, Inches(4), Inches(6), Inches(8), Inches(0.6),
         "在VitalDB数据集(6057例)上验证，系统表现出强泛化能力和鲁棒性",
         font_size=11, color=DARK_GRAY)

# ==================== 第6张：总结 ====================
slide6 = prs.slides.add_slide(prs.slide_layouts[6])

background = slide6.background
fill = background.fill
fill.solid()
fill.fore_color.rgb = DARK_BLUE

# 标题
add_text(slide6, Inches(0), Inches(1), Inches(13.333), Inches(0.8),
         "项目总结与展望", font_size=28, color=WHITE, bold=True, align=PP_ALIGN.CENTER)

# 三个核心优势
advantages = [
    ("高精度预测", "MAE 1.10 mmol/L\nR² 0.80\nCEG A+B 95.4%"),
    ("国产芯片方案", "GD32F303CBT6\n完全自主可控\n成本优势明显"),
    ("技术创新突破", "纯软件同步±1μs\nPLV跨模态耦合\nResNet34-1D回归"),
]

for i, (title, desc) in enumerate(advantages):
    x = 2 + i * 3.5

    # 卡片
    add_shape(slide6, Inches(x), Inches(2.2), Inches(3), Inches(2.8), fill_color=MEDIUM_BLUE)

    # 标题
    add_text(slide6, Inches(x), Inches(2.4), Inches(3), Inches(0.5),
             title, font_size=16, color=GOLD, bold=True, align=PP_ALIGN.CENTER)

    # 描述
    add_multiline_text(slide6, Inches(x+0.2), Inches(3.1), Inches(2.6), Inches(1.5),
                       desc.split('\n'), font_size=12, color=GRAY)

# 高亮框
add_shape(slide6, Inches(2), Inches(5.5), Inches(9.333), Inches(0.8),
          fill_color=MEDIUM_BLUE, line_color=GOLD)
add_text(slide6, Inches(2), Inches(5.5), Inches(9.333), Inches(0.8),
         "为智能穿戴医疗设备提供可靠的国产化解决方案，助力慢性病管理与远程健康监护",
         font_size=14, color=WHITE, align=PP_ALIGN.CENTER)

# 底部
add_text(slide6, Inches(0), Inches(6.8), Inches(13.333), Inches(0.5),
         "光影心迹队 · 成都信息工程大学 · 2026年研究生电子设计竞赛",
         font_size=12, color=GRAY, align=PP_ALIGN.CENTER)

# 保存
output_path = "E:/Claude/fristcc/GD32研电赛文档/ppt/研电赛_光影心迹队_无创血糖检测系统_专业版.pptx"
prs.save(output_path)
print(f"\n✅ PPT生成成功！")
print(f"📍 路径: {output_path}")
print(f"📊 共 {len(prs.slides)} 页幻灯片")
