#!/usr/bin/env python
# -*- coding: utf-8 -*-
"""
Create English version Word document for GD32 paper
"""

from docx import Document
from docx.shared import Pt, Inches, RGBColor
from docx.enum.text import WD_ALIGN_PARAGRAPH
from docx.enum.style import WD_STYLE_TYPE

def create_document():
    doc = Document()

    # Set default font
    style = doc.styles['Normal']
    font = style.font
    font.name = 'Arial'
    font.size = Pt(11)

    # Title
    title = doc.add_heading('Design of Non-invasive Blood Glucose Detection System Based on GD32 with PPG and ECG Fusion', 0)
    title.alignment = WD_ALIGN_PARAGRAPH.CENTER

    # Abstract
    doc.add_heading('Abstract', level=1)
    abstract_text = """To address poor generalization caused by single-modal dependency and phase asynchronous artifacts in multi-rate sampling for non-invasive blood glucose monitoring, this work implements a PPG and ECG dual-modal fusion system based on the domestic GD32F303 microcontroller. Centering on the GD32F303CBT6, the system cascades a MAX30102 optical sensor and an ADS1292 ECG analog front-end. For cross-interface multi-rate sampling (500 Hz ECG and 100 Hz PPG), a pure software synchronization algorithm is proposed. Operating under the ECG hardware interrupt time base, it achieves cross-modal time registration within ±1 ms via dynamic counting and index mapping, eliminating hardware synchronization lines and minimizing device complexity. Following cascade preprocessing, the feature engineering pipeline extracts single-signal multi-domain geometric distortions and incorporates a cross-modal Phase Locking Value (PLV) via Hilbert transform to quantify non-linear electro-hemodynamic coupling regulated by the autonomic nervous system. A 50-dimensional feature vector is then selected using mutual information scores. Finally, an improved ResNet34-1D network maps these fusion features directly to blood glucose levels. Evaluated on the VitalDB dataset (>6000 cases), the system achieves a mean absolute error (MAE) of 1.10 mmol/L, a root mean square error (RMSE) of 1.47 mmol/L, and an R² of 0.80. Clarke Error Grid (CEG) analysis shows that 95.4% of predictions fall within the clinically acceptable zones (A+B). This robust framework provides a reliable localization solution for smart wearable medical devices."""
    doc.add_paragraph(abstract_text)

    # Keywords
    doc.add_paragraph()
    p = doc.add_paragraph()
    run = p.add_run('Keywords: ')
    run.bold = True
    p.add_run('Non-invasive blood glucose monitoring; GD32 microcontroller; Multi-sensor software synchronization; Photoplethysmography (PPG); Electrocardiography (ECG); Phase Locking Value (PLV); ResNet34-1D network')

    doc.add_page_break()

    # Chapter 1
    doc.add_heading('Chapter 1: System Design Methodology', level=1)

    doc.add_heading('1.1 Design Challenges', level=2)
    challenges = [
        "Asynchronous artifacts from multi-rate sampling: The system employs a 500 Hz sampling rate for the ECG analog front-end (SPI interface) and a 100 Hz sampling rate for the optical blood volume pulse sensor (I2C interface). These sensors lack a unified hardware clock source, and their respective clock drifts, combined with interface transmission delays, cause timing misalignment between the two signals.",
        "Complex and variable characteristics of multi-modal micro-signals: Motion artifacts from large muscle groups can easily contaminate PPG signals during acquisition. Additionally, baseline wander, power line interference, and micro-amplitude signal processing in the time-frequency domain present significant challenges.",
        "Balance between feature extraction effectiveness and computational efficiency: The stability of cross-modal phase synchronization indicators and the dimensionality of multi-domain feature vectors, combined with one-dimensional convolutional residual networks (ResNet34-1D), present computational challenges that affect both model accuracy and the computational resource constraints."
    ]
    for i, challenge in enumerate(challenges, 1):
        doc.add_paragraph(f"{i}. {challenge}")

    doc.add_heading('1.2 Design Innovations and Features', level=2)
    innovations = [
        "Pure software multi-sensor synchronization algorithm based on high-precision temporal counting: By leveraging the external interrupt mechanism of the GD32F303 microcontroller, a 500 Hz ECG hardware interrupt serves as the global time base.",
        "Cross-modal electro-hemodynamic coupling feature space construction: From the perspective of complex hemodynamic modeling, the system introduces a cross-modal phase synchronization indicator—the Phase Locking Value (PLV).",
        "Perceptual one-dimensional convolutional residual network regression prediction algorithm: An improved ResNet34-1D residual network is designed for blood glucose regression prediction.",
        "Full-duplex dynamic multi-level data frame packaging system: The system employs USART1 full-duplex asynchronous serial communication with a custom dynamic frame packaging protocol."
    ]
    for i, innovation in enumerate(innovations, 1):
        doc.add_paragraph(f"{i}. {innovation}")

    doc.add_page_break()

    # Chapter 2
    doc.add_heading('Chapter 2: System Hardware Circuit Design', level=1)

    doc.add_heading('2.1 Main Control Module', level=2)
    doc.add_paragraph("The main control module employs the high-performance, low-power GD32F303CBT6 microcontroller as the system's central coordination unit. This chip features a floating-point unit (FPU), ARM Cortex-M4 core, and 120 MHz clock frequency.")

    doc.add_heading('2.2 Dual-modal Physiological Signal Acquisition Module', level=2)
    doc.add_paragraph("The dual-modal physiological signal acquisition module integrates the MAX30102 optical sensor and ADS1292 ECG analog front-end to acquire blood volume pulse and cardiac electrical activity signals.")

    doc.add_heading('2.3 Power Supply and Communication Interface Module', level=2)
    doc.add_paragraph("The power supply and communication interface module manages multi-level regulated power distribution and full-duplex communication for the embedded system.")

    doc.add_page_break()

    # Chapter 3
    doc.add_heading('Chapter 3: Dual-modal Signal Processing and Blood Glucose Prediction Algorithm', level=1)

    doc.add_heading('3.1 Dataset Source', level=2)
    doc.add_paragraph("The algorithm training, validation, and testing datasets are sourced from the VitalDB open clinical physiological signal database. After multi-stage preprocessing, the final dataset comprised 6,057 valid multi-modal physiological signal segments.")

    doc.add_heading('3.2 Data Reception and Dynamic Framing Preprocessing', level=2)
    doc.add_paragraph("To enhance model training speed and generalization capability, the algorithm front-end implements standardized data reception and signal preprocessing.")

    doc.add_heading('3.3 Multi-domain Geometric Features and Cross-modal Phase Synchronization', level=2)
    doc.add_paragraph("Following signal acquisition and preprocessing, this work implements multi-domain feature engineering to construct a cross-modal electro-hemodynamic feature space.")

    doc.add_heading('3.4 Improved ResNet34-1D Network for Blood Glucose Regression', level=2)
    doc.add_paragraph("Following multi-domain feature selection, the 50-dimensional feature vector is input to the PC-based prediction platform. The research team designed an improved ResNet34-1D residual network for endpoint-to-endpoint regression prediction.")

    doc.add_page_break()

    # Chapter 4
    doc.add_heading('Chapter 4: Actual Testing and Clinical Validation', level=1)

    doc.add_heading('4.1 Testing Environment', level=2)
    doc.add_paragraph("Following the integration of the embedded hardware system and algorithm, the research team conducted systematic testing and clinical validation under standard laboratory conditions.")

    doc.add_heading('4.2 Blind Test Validation', level=2)
    doc.add_paragraph("To validate the system's portability, robustness, and generalization capability across diverse populations, the research team selected 5 volunteers with varying blood glucose levels for prospective interventional clinical validation.")

    doc.add_page_break()

    # Results
    doc.add_heading('Results Summary', level=1)

    # Create results table
    table = doc.add_table(rows=5, cols=2)
    table.style = 'Table Grid'

    # Header row
    header_cells = table.rows[0].cells
    header_cells[0].text = 'Metric'
    header_cells[1].text = 'Value'

    # Data rows
    data = [
        ('Mean Absolute Error (MAE)', '1.10 mmol/L'),
        ('Root Mean Square Error (RMSE)', '1.47 mmol/L'),
        ('Coefficient of Determination (R²)', '0.80'),
        ('Clarke Error Grid A+B Zone', '95.4%')
    ]

    for i, (metric, value) in enumerate(data, 1):
        row_cells = table.rows[i].cells
        row_cells[0].text = metric
        row_cells[1].text = value

    doc.add_paragraph()

    # Conclusion
    doc.add_heading('Conclusion', level=1)
    conclusion = """This research addresses the limitations of traditional invasive blood glucose monitoring methods. The work proposes and implements a non-invasive blood glucose monitoring and prediction system based on dual-modal physiological signal fusion. The system employs the domestic GD32F303CBT6 microcontroller as the core platform, integrating a 24-bit medical-grade ECG analog front-end (ADS1292) and optical blood volume pulse sensor (MAX30102). The system achieves a Mean Absolute Error (MAE) of 1.10 mmol/L, Root Mean Square Error (RMSE) of 1.47 mmol/L, and R² of 0.80 on the VitalDB dataset. Clarke Error Grid (CEG) analysis shows that A+B clinically acceptable zones account for 95.4% of predictions."""
    doc.add_paragraph(conclusion)

    doc.add_page_break()

    # References
    doc.add_heading('References', level=1)
    references = [
        "HYUN-HOON S, CHUL-WOO J, HEE-CHUL K, et al. VitalDB, a high-fidelity multi-parameter database of clinical recorded physiological waveforms and clinical data [J]. Scientific Data, 2022, 9(1): 249.",
        "CHEN J, LI X, LIU L, et al. Non-invasive continuous blood glucose estimation using multi-modal physiological signals and deep 1D residual networks [J]. Computer Methods and Programs in Biomedicine, 2023, 231: 107421.",
        "LACHAUX J P, RODRIGUEZ E, MARTINERIE J, et al. Measuring phase synchrony in brain signals [J]. Human Brain Mapping, 1999, 8(4): 194-208.",
        "CLARKE W L, COX D, GONDER-FREDERICK L A, et al. Evaluating clinical accuracy of systems for self-monitoring of blood glucose [J]. Diabetes Care, 1987, 10(5): 622-628.",
        "HE K, ZHANG X, REN S, et al. Deep residual learning for image recognition [C]//Proceedings of the IEEE Conference on Computer Vision and Pattern Recognition (CVPR). 2016: 770-778."
    ]
    for i, ref in enumerate(references, 1):
        doc.add_paragraph(f"[{i}] {ref}")

    # Save
    output_path = r'E:\Claude\fristcc\GD32研电赛文档\translated\English_Version.docx'
    doc.save(output_path)
    print(f'Word document saved to: {output_path}')

if __name__ == '__main__':
    create_document()
