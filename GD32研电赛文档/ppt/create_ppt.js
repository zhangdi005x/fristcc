const pptxgen = require('pptxgenjs');
const html2pptx = require('C:/Users/30528/.agents/skills/powerpoint/scripts/html2pptx');
const path = require('path');

async function createPresentation() {
    const pptx = new pptxgen();
    pptx.layout = 'LAYOUT_16x9';
    pptx.author = '光影心迹队';
    pptx.title = '基于GD32的PPG与ECG融合无创血糖检测系统设计';
    pptx.subject = '2026年研究生电子设计竞赛';

    const slidesDir = 'E:/Claude/fristcc/GD32研电赛文档/ppt/slides';

    const slideFiles = [
        '01-title.html',
        '02-background.html',
        '03-architecture.html',
        '04-hardware.html',
        '05-algorithm.html',
        '06-results.html'
    ];

    for (const file of slideFiles) {
        const htmlPath = path.join(slidesDir, file);
        console.log(`Converting: ${file}`);
        await html2pptx(htmlPath, pptx);
    }

    // 用PptxGenJS直接创建最后一张总结幻灯片
    console.log('Creating: 07-conclusion (PptxGenJS)');
    const slide7 = pptx.addSlide();
    slide7.background = { color: '1A3A5C' };

    slide7.addText('项目总结与展望', {
        x: 0, y: 0.8, w: 10, h: 0.6,
        fontSize: 28, fontFace: 'Arial',
        color: 'FFFFFF', bold: true,
        align: 'center'
    });

    // 三个指标卡片
    const metrics = [
        { label: 'MAE', value: '1.10', unit: 'mmol/L' },
        { label: 'R²', value: '0.80', unit: '' },
        { label: 'CEG A+B', value: '95.4%', unit: '' }
    ];

    metrics.forEach((m, i) => {
        const x = 1.5 + i * 2.8;
        slide7.addShape(pptx.shapes.ROUNDED_RECTANGLE, {
            x, y: 2, w: 2.2, h: 1.4,
            fill: { color: '2D5F8A' },
            rectRadius: 0.1
        });
        slide7.addText(m.label, {
            x, y: 2.1, w: 2.2, h: 0.4,
            fontSize: 12, fontFace: 'Arial',
            color: 'D4A84B', bold: true,
            align: 'center'
        });
        slide7.addText(m.value, {
            x, y: 2.5, w: 2.2, h: 0.5,
            fontSize: 24, fontFace: 'Arial',
            color: 'FFFFFF', bold: true,
            align: 'center'
        });
        if (m.unit) {
            slide7.addText(m.unit, {
                x, y: 3, w: 2.2, h: 0.3,
                fontSize: 10, fontFace: 'Arial',
                color: '8FA8BE',
                align: 'center'
            });
        }
    });

    // 高亮框
    slide7.addShape(pptx.shapes.ROUNDED_RECTANGLE, {
        x: 1.5, y: 3.8, w: 7, h: 0.6,
        fill: { color: '2D5F8A' },
        line: { color: 'D4A84B', width: 1 },
        rectRadius: 0.1
    });
    slide7.addText('为智能穿戴医疗设备提供可靠的国产化解决方案', {
        x: 1.5, y: 3.8, w: 7, h: 0.6,
        fontSize: 14, fontFace: 'Arial',
        color: 'FFFFFF',
        align: 'center', valign: 'middle'
    });

    // 底部
    slide7.addText('光影心迹队 · 2026年研究生电子设计竞赛', {
        x: 0, y: 4.8, w: 10, h: 0.4,
        fontSize: 11, fontFace: 'Arial',
        color: '8FA8BE',
        align: 'center'
    });

    const outputPath = 'E:/Claude/fristcc/GD32研电赛文档/ppt/研电赛_光影心迹队_无创血糖检测系统.pptx';
    await pptx.writeFile({ fileName: outputPath });
    console.log(`\n✅ PPT生成成功！`);
    console.log(`📍 路径: ${outputPath}`);
}

createPresentation().catch(console.error);
