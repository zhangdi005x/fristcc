# Design of Non-invasive Blood Glucose Detection System Based on GD32 with PPG and ECG Fusion

## Abstract

To address poor generalization caused by single-modal dependency and phase asynchronous artifacts in multi-rate sampling for non-invasive blood glucose monitoring, this work implements a PPG and ECG dual-modal fusion system based on the domestic GD32F303 microcontroller. Centering on the GD32F303CBT6, the system cascades a MAX30102 optical sensor and an ADS1292 ECG analog front-end. For cross-interface multi-rate sampling (500 Hz ECG and 100 Hz PPG), a pure software synchronization algorithm is proposed. Operating under the ECG hardware interrupt time base, it achieves cross-modal time registration within ±1 ms via dynamic counting and index mapping, eliminating hardware synchronization lines and minimizing device complexity. Following cascade preprocessing, the feature engineering pipeline extracts single-signal multi-domain geometric distortions and incorporates a cross-modal Phase Locking Value (PLV) via Hilbert transform to quantify non-linear electro-hemodynamic coupling regulated by the autonomic nervous system. A 50-dimensional feature vector is then selected using mutual information scores. Finally, an improved ResNet34-1D network maps these fusion features directly to blood glucose levels. Evaluated on the VitalDB dataset (>6000 cases), the system achieves a mean absolute error (MAE) of 1.10 mmol/L, a root mean square error (RMSE) of 1.47 mmol/L, and an R² of 0.80. Clarke Error Grid (CEG) analysis shows that 95.4% of predictions fall within the clinically acceptable zones (A+B). This robust framework provides a reliable localization solution for smart wearable medical devices.

**Keywords:** Non-invasive blood glucose monitoring; GD32 microcontroller; Multi-sensor software synchronization; Photoplethysmography (PPG); Electrocardiography (ECG); Phase Locking Value (PLV); ResNet34-1D network

---

## Chapter 1: System Design Methodology

### 1.1 Design Challenges

For the design and development of high-precision non-invasive blood glucose monitoring and prediction systems, the following key technical challenges must be addressed:

1. **Asynchronous artifacts from multi-rate sampling:** The system employs a 500 Hz sampling rate for the ECG analog front-end (SPI interface) and a 100 Hz sampling rate for the optical blood volume pulse sensor (I2C interface). These sensors lack a unified hardware clock source, and their respective clock drifts, combined with interface transmission delays, cause timing misalignment between the two signals. Such asynchronous artifacts compromise the intrinsic phase alignment of electro-hemodynamic modalities, leading to phase distortion and degraded regression accuracy of the predictive model.

2. **Complex and variable characteristics of multi-modal micro-signals:** Motion artifacts from large muscle groups can easily contaminate PPG signals during acquisition. Additionally, baseline wander, power line interference, and micro-amplitude signal processing in the time-frequency domain present significant challenges. Furthermore, the combined analysis of PPG and ECG signals involves complex physiological system interactions where information dimensions are relatively limited. Blood glucose concentration is regulated through multi-pathway neural circuits, and single-modal approaches struggle to achieve comprehensive analysis from limited information sources, making the model vulnerable to overfitting and poor generalization.

3. **Balance between feature extraction effectiveness and computational efficiency:** The stability of cross-modal phase synchronization indicators and the dimensionality of multi-domain feature vectors, combined with one-dimensional convolutional residual networks (ResNet34-1D), present computational challenges that affect both model accuracy and the computational resource constraints, power consumption, and latency requirements of edge devices. This presents a critical engineering challenge in achieving real-time monitoring and user experience while optimizing edge computing performance.

### 1.2 Design Innovations and Features

Based on the aforementioned design challenges, this work presents a comprehensive solution spanning hardware architecture, embedded design, signal processing algorithms, and machine learning. The key innovations are summarized as follows:

1. **Pure software multi-sensor synchronization algorithm based on high-precision temporal counting:** By leveraging the external interrupt mechanism of the GD32F303 microcontroller, a 500 Hz ECG hardware interrupt serves as the global time base. Through state machines and dynamic counting, the 100 Hz PPG sampling is precisely synchronized with index mapping, achieving real-time cross-interface data alignment with timing errors within ±1 microsecond. This approach ensures medical-grade synchronization accuracy while eliminating the need for synchronization wires, reducing PCB complexity and hardware BOM costs.

2. **Cross-modal electro-hemodynamic coupling feature space construction:** From the perspective of complex hemodynamic modeling, the system introduces a cross-modal phase synchronization indicator—the Phase Locking Value (PLV)—to quantify the electro-hemodynamic coupling characteristics. Through Hilbert transform, the instantaneous phase of ECG R-peaks and PPG signals is extracted, and the PLV is calculated based on a defined time window. This indicator directly reflects the nonlinear coupling strength between the cardiovascular system and blood glucose regulation, demonstrating strong robustness against motion artifacts, contact impedance, skin tone, and other interfering factors, thereby overcoming the limitations of traditional single-signal approaches.

3. **Perceptual one-dimensional convolutional residual network regression prediction algorithm:** An improved ResNet34-1D residual network is designed for blood glucose regression prediction. The network incorporates multi-scale perceptual one-dimensional convolutional kernels that effectively extract ECG morphological features, PPG time-frequency features, and cross-modal PLV features with spatial feature compression capabilities. Through residual connections, the network addresses gradient vanishing and enables effective training on large-scale datasets (VitalDB with >6000 cases), achieving high-precision dynamic blood glucose concentration mapping.

4. **Full-duplex dynamic multi-level data frame packaging system:** The system employs USART1 full-duplex asynchronous serial communication with a custom dynamic frame packaging protocol, ensuring reliable transmission of dual-modal high-frequency data streams with low latency and ultra-low bit error rates. Through PC-based software algorithms, the system effectively compensates for frequency domain artifacts, baseline wander, and power line interference, providing a highly integrated, hardware-software co-designed edge computing solution.

### 1.3 Verification Methods

The system validation employs a three-tier testing methodology combining edge hardware acquisition, PC-based software algorithms, and distributed edge-cloud collaboration. The verification framework encompasses four key dimensions:

**First Tier - Edge Hardware Circuit Design:** The GD32F303CBT6 microcontroller serves as the core of the embedded acquisition front-end. The hardware design integrates the MAX30102 optical sensor and ADS1292 ECG analog front-end to acquire raw signals from blood volume pulse and cardiac electrical activity. The circuit design and PCB layout strictly adhere to medical signal acquisition impedance matching specifications, ensuring the fidelity of micro-signal acquisition at the hardware front-end.

**Second Tier - Multi-sensor Software Synchronization and Frame Packaging:** Utilizing the external interrupt mechanism, a 500 Hz ECG hardware interrupt serves as the global time base. Through state machines and dynamic counting, the 100 Hz optical sensor sampling is precisely synchronized. The system employs character-based dynamic framing with identifiers "ECG:CH1,CH2" and "PPG:R,IR" for dual-modal data streams, transmitted via USART1 at 115200 bps to the PC host.

**Third Tier - Signal Processing and Feature Engineering:** The PC-based platform implements multi-threaded parallel reception, bit-level alignment, and dynamic framing preprocessing algorithms. Raw data streams are parsed through character matching and dynamic segmentation to reconstruct dual-channel ECG and PPG original data matrices. The preprocessing module includes DC component removal, 0.5-40 Hz bandpass filtering, 60 Hz adaptive notch filtering, and median filtering to eliminate frequency domain artifacts, baseline wander, and power line interference.

**Fourth Tier - High-level Algorithm Validation and Visualization:** Through the integrated software platform, preprocessed signals undergo multi-domain feature extraction. Time-frequency features, cross-modal PLV indicators, and 50-dimensional feature vectors are computed. The improved ResNet34-1D network performs real-time blood glucose concentration prediction, with results synchronized and displayed through a dynamic GUI interface. This approach validates the effectiveness and clinical applicability of the proposed algorithm.

---

## Chapter 2: System Hardware Circuit Design

The system centers on the GD32F303CBT6 microcontroller, with the overall architecture divided into edge hardware acquisition and machine learning prediction layers.

**Edge Hardware Acquisition Layer:** Multi-level low-power analog modules provide precision voltage references supporting dual-modal signal acquisition. The cascaded MAX30102 optical sensor and ADS1292 ECG analog front-end acquire high-fidelity raw signals from blood volume pulse and cardiac electrical activity. The embedded low-level software implements high-precision temporal counting algorithms to address multi-rate sampling timing synchronization, achieving cross-interface data alignment within ±1 microsecond. Dual-modal data streams are packaged into identifiable frames ("ECG:CH1,CH2" and "PPG:R,IR") through USART1 at 115200 bps for full-duplex transmission to the host platform.

**Machine Learning Prediction Layer:** The host platform receives character streams through bit-level alignment, implementing signal preprocessing modules that eliminate frequency domain artifacts, baseline wander, and power line interference. Multi-domain feature extraction algorithms compute time-frequency features, cross-modal PLV indicators, and 50-dimensional feature vectors. The improved ResNet34-1D regression model performs real-time blood glucose concentration prediction, with results displayed through dynamic GUI rendering.

The system architecture is illustrated in Figure 2-1.

**Figure 2-1:** System Block Diagram

The hardware edge system comprises four integrated modules: main controller, dual-modal signal acquisition, communication interface, and power management, functioning collaboratively as follows:

### 2.1 Main Control Module

The main control module employs the high-performance, low-power GD32F303CBT6 microcontroller as the system's central coordination unit. This chip features a floating-point unit (FPU), ARM Cortex-M4 core, and 120 MHz clock frequency. Its external interrupt mechanism enables microsecond-level precision synchronization between multi-rate sensors. The microcontroller simultaneously manages hardware I2C bus lines and external interrupt GPIO pins to respond to and read 100 Hz MAX30102 optical sensor dual-channel raw data, while controlling the hardware SPI interface and external interrupt lines to read 500 Hz ADS1292 ECG data via the DRDY signal. To eliminate timing artifacts from multi-rate sampling, the firmware implements a high-precision temporal counting algorithm using 500 Hz ECG interrupts as the global time base, synchronizing 100 Hz PPG sampling with dynamic counting and index mapping to achieve cross-interface data alignment within ±1 microsecond. Dual-channel data streams are packaged into character-based identifiable frames ("ECG:CH1,CH2" and "PPG:R,IR") and transmitted via USART1 at 115200 bps to the PC host.

The main control module schematic and implementation are shown in Figures 2-3(a) and 2-3(b) respectively.

**Figure 2-3:** Main Control Module (a) Schematic, (b) Implementation

### 2.2 Dual-modal Physiological Signal Acquisition Module

The dual-modal physiological signal acquisition module integrates the MAX30102 optical sensor and ADS1292 ECG analog front-end to acquire blood volume pulse and cardiac electrical activity signals.

**Optical Blood Volume Pulse (PPG) Acquisition:** The system employs the MAX30102 chip to extract blood volume pulse signals from peripheral microcirculation. To prevent LED flickering and transient power fluctuations from contaminating the micro-amplitude analog signals, the chip VDD pin connects to a 1.8V low-noise analog power supply, while the LED drive voltage (VLED) connects to a 3.3V regulated power source. The chip interfaces with the GD32F303CBT6 hardware I2C0 at 400 kHz, continuously outputting dual-channel raw signals. An external interrupt (INT) pin triggers when the FIFO reaches the preset threshold, generating data-ready notifications at 100 Hz.

**Electrocardiography (ECG) Acquisition:** The system employs the 24-bit medical-grade analog front-end ADS1292 to acquire cardiac electrical activity signals, capturing the electrophysiological characteristics of the autonomic nervous system. The chip's analog supply (AVDD) connects to 3.3V through an LDO with multi-stage filtering, while the digital supply (DVDD) connects to 3.3V with separate grounding. The module interfaces with medical-grade Ag/AgCl electrodes through a high-pass filter and instrumentation amplifier with anti-aliasing filtering. The chip communicates via the hardware SPI0 interface. To maintain synchronization with the edge temporal counting algorithm, the ADS1292 DRDY pin connects to the highest-priority external interrupt pin. Each 500 Hz conversion triggers a falling edge interrupt, establishing the system's global time reference and enabling precise 100 Hz PPG sampling synchronization within ±1 microsecond.

The dual-modal signal acquisition module schematic and implementation are shown in Figures 2-4(a) and 2-4(b) respectively.

**Figure 2-4:** Dual-modal Signal Acquisition Module (a) Schematic, (b) Implementation

### 2.3 Power Supply and Communication Interface Module

The power supply and communication interface module manages multi-level regulated power distribution and full-duplex communication for the embedded system.

**Power Management:** The system connects to external USB-5V DC power through a standard Type-C interface, featuring multi-level LDO regulation to generate stable VCC-3.3V power for the main controller and peripheral chips. To prevent power line interference and LED flickering from contaminating micro-amplitude analog signals, the system employs separate analog power regulation, providing a dedicated high-stability PPG3.3V analog supply for the MAX30102 front-end with LC filtering elements to minimize power line noise coupling.

**Communication Interface:** The microcontroller packages dual-modal data into identifiable frames and transmits via USART1 at 115200 bps through a CH340X USB-to-serial converter to the Type-C interface, achieving hardware-integrated communication with the PC host.

The power supply and communication interface module schematic and implementation are shown in Figures 2-5(a) and 2-5(b) respectively.

**Figure 2-5:** Power Supply and Communication Interface Module (a) Schematic, (b) Implementation

---

## Chapter 3: Dual-modal Signal Processing and Blood Glucose Prediction Algorithm Implementation

### 3.1 Dataset Source

The algorithm training, validation, and testing datasets are sourced from the VitalDB open clinical physiological signal database. This database contains high-fidelity multi-parameter recordings from surgical patients under general anesthesia. To meet the requirements of dual-modal electro-hemodynamic feature extraction, the research team implemented multi-stage signal quality screening and preprocessing. Records with severe signal loss, segmental absence, or excessive noise were excluded. Through statistical analysis of signal variance, non-stationary segments with arrhythmia, electrode detachment, and abnormal waveform fragments were identified. Time-matching algorithms were applied to precisely select segments with concurrent ECG and PPG signals and high-quality clinical blood glucose reference values.

After multi-stage preprocessing, the final dataset comprised 6,057 valid multi-modal physiological signal segments. Each segment contains simultaneously recorded 500 Hz ECG signals and 100 Hz PPG signals. The cohort includes 3,145 males and 2,912 females, with mean age 56.8 years and mean weight 68.4 kg. Blood glucose labels span the full range from hypoglycemia through normoglycemia to hyperglycemia, demonstrating strong statistical power and effectively supporting model generalization capability and clinical applicability. The dataset distribution and technical specifications are shown in Table 3-1.

**Table 3-1:** Dataset Distribution and Specifications

### 3.2 Data Reception and Dynamic Framing Preprocessing Algorithm Design

To enhance model training speed and generalization capability, the algorithm front-end implements standardized data reception and signal preprocessing. The research team filtered and selected 6,057 valid dual-modal synchronized samples, partitioned in a 4:1 ratio into training-validation sets (80%) for improved one-dimensional convolutional residual network training and optimization, and independent test sets (20%) to evaluate model performance on unknown data and assess dynamic blood glucose regression accuracy.

**Data Reception:** The PC-based software platform employs high-level multi-threaded parallel reception and bit-level alignment algorithms. Through optimized serial port communication and threading, raw character streams are received asynchronously and parsed through dynamic framing protocols. The algorithm identifies predefined frame header and tail structures, performing character-based pattern matching and dynamic segmentation to accurately extract 500 Hz dual-channel ECG data and 100 Hz dual-channel PPG data with millisecond-level processing latency.

**Preprocessing Pipeline:** Following dual-channel data reception and dynamic framing, the preprocessing pipeline addresses frequency domain artifacts including baseline wander, power line interference, and high-frequency noise. The preprocessing module first removes DC components through a first-order adaptive filter, then applies a 0.5-40 Hz Butterworth bandpass filter to preserve ECG QRS complex features and PPG morphological characteristics. To mitigate 50 Hz power line interference, a 60 Hz adaptive notch filter provides frequency-selective attenuation. Finally, a median filter adaptively removes impulsive noise and motion artifacts while preserving signal waveform integrity.

**Normalization:** The preprocessing terminal implements min-max normalization and Z-score standardization to scale signals to the [0,1] range, enhancing feature extraction robustness across skin tones and contact conditions. The Z-score transformation converts signals to standard normal distribution, unifying multi-modal feature scales and improving convergence speed for one-dimensional convolutional network blood glucose mapping.

The raw signal waveforms and preprocessing results are compared in Figure 3-1.

### 3.3 Multi-domain Geometric Features and Cross-modal Phase Synchronization Algorithm Design

Following signal acquisition and preprocessing, this work implements multi-domain feature engineering to construct a cross-modal electro-hemodynamic feature space. The feature extraction encompasses single-signal multi-domain geometric distortions and cross-modal phase synchronization indicators, providing a comprehensive multi-dimensional feature space for blood glucose prediction.

**Single-signal Multi-domain Feature Extraction:** The algorithm performs multi-domain analysis on ECG signals, extracting R-peak morphological features, RR interval variability, and time-frequency domain statistical features through QRS complex detection. For PPG signals, the algorithm computes first and second derivatives to extract systolic peak characteristics, dicrotic notch features, and pulse wave velocity-related parameters, capturing dynamic blood volume pulse variations.

**Cross-modal Phase Synchronization (PLV):** To quantify the nonlinear coupling strength between cardiovascular and blood glucose regulation systems, the system implements a cross-modal phase locking algorithm. Through Hilbert transform, ECG R-peaks and PPG signals are mapped to the analytic signal domain, extracting instantaneous phase time series. The PLV indicator is calculated within defined time windows, yielding values between 0 and 1. This indicator directly reflects the nonlinear coupling strength of the autonomic nervous system regulating cardiovascular function, demonstrating strong robustness against motion artifacts, contact impedance, skin tone, and other interfering factors.

**Feature Selection:** To eliminate redundant information and reduce dimensionality, the system implements mutual information-based feature selection. By computing the mutual information scores between each feature and the dynamic blood glucose reference label, the system selects the top 50 features with the strongest correlation. This approach maintains feature complementarity while reducing computational complexity, improving algorithm efficiency, and preserving the electro-hemodynamic dual-modal coupling characteristics for high-precision blood glucose prediction.

### 3.4 Improved ResNet34-1D Network for Blood Glucose Regression Model Construction

Following multi-domain feature selection, the 50-dimensional feature vector is input to the PC-based prediction platform. To construct the nonlinear mapping between multi-dimensional feature space and dynamic blood glucose concentration, the research team designed an improved ResNet34-1D residual network for endpoint-to-endpoint regression prediction. The network employs multi-scale perceptual one-dimensional convolutional kernels that effectively extract ECG morphological features, PPG time-frequency features, and cross-modal PLV features with spatial feature compression capabilities.

**Network Architecture:** The improved ResNet34-1D network incorporates residual connections to address gradient vanishing during deep network training. Through residual learning, the network effectively maps complex nonlinear relationships between input features and blood glucose concentrations. The global average pooling layer aggregates feature maps, while the fully connected regression layer outputs predicted blood glucose values. This architecture enables effective training on large-scale datasets (>6000 cases from VitalDB), achieving high-precision dynamic blood glucose concentration mapping.

**Training Strategy:** The model training employs Mean Squared Error (MSE) as the loss function with the Adam optimizer for global optimum search. To enhance model generalization and prevent overfitting, the system implements early stopping with learning rate scheduling. During each training epoch, validation set blood glucose prediction errors are computed, and training terminates when validation loss ceases to decrease, preventing overfitting and improving clinical applicability.

**Clinical Validation Metrics:** To comprehensively evaluate model prediction accuracy and generalization capability, the research team employed both statistical and clinical medical dual-perspective evaluation. The system computes Mean Absolute Error (MAE), Root Mean Square Error (RMSE), and Coefficient of Determination (R²) between predicted values and clinical labels, assessing regression prediction accuracy. Additionally, the Clarke Error Grid (CEG) analysis standard for non-invasive blood glucose monitoring is employed to evaluate clinical safety and prediction acceptability. The standard divides prediction zones into A, B, C, D, and E regions, where zones A and B represent clinically acceptable and safe ranges.

**Test Set Validation Results:** On the VitalDB independent test set, the system achieved a Mean Absolute Error (MAE) of 1.10 mmol/L, Root Mean Square Error (RMSE) of 1.47 mmol/L, and R² of 0.80. Clarke Error Grid (CEG) analysis shows that A+B clinically acceptable zones account for 95.4% of predictions, demonstrating strong generalization capability for dynamic blood glucose regression prediction. The model training convergence and test set performance metrics are shown in Figure 3-2.

**Figure 3-2:** Improved ResNet34-1D Blood Glucose Regression Model Comprehensive Performance Evaluation

---

## Chapter 4: Actual Testing and Clinical Validation

### 4.1 Testing Environment

Following the integration of the embedded hardware system and algorithm, the research team conducted systematic testing and clinical validation under standard laboratory conditions. Testing was performed at ambient temperature (25°C) with electromagnetic shielding to eliminate environmental interference. Prior to testing, subjects rested in a seated position with emotional stabilization to ensure signal quality. During hardware testing, dual-channel standardized operations were performed, with the MAX30102 optical sensor and Ag/AgCl electrodes connected to the dual-modal signal acquisition device. The system was powered on, and the PC host issued control commands to initiate synchronized acquisition by the GD32F303CBT6, ADS1292, and MAX30102.

The dual-modal data streams were processed through edge temporal counting algorithms and dynamic frame packaging, transmitted via USART1 at 115200 bps to the PC host. The host software performed parallel reception, bit-level alignment, dynamic framing, DC removal, bandpass filtering, adaptive notch filtering, and median filtering. Following preprocessing, multi-domain geometric features, cross-modal PLV indicators, and 50-dimensional feature vectors were extracted. The pre-trained ResNet34-1D regression model performed real-time blood glucose concentration prediction, with results displayed through a dynamic GUI showing real-time non-invasive blood glucose monitoring trends.

### 4.2 Blind Test Validation

To validate the system's portability, robustness, and generalization capability across diverse populations, the research team selected 5 volunteers with varying blood glucose levels (including subjects with diabetes) for prospective interventional clinical validation. The system was tested in blind blood glucose prediction mode against fingerstick capillary blood glucose measurements using a GA-3 glucometer as the clinical reference standard. The 5 blind test subjects were not included in the system's training dataset (VitalDB). Testing was conducted under standardized dietary and activity conditions.

Table 4-1 summarizes the demographic information and blood glucose comparison results for the 5 blind test subjects.

**Table 4-1:** Blind Test Subject Demographics and Blood Glucose Comparison Results

From the clinical and statistical results, the non-invasive blood glucose predictions from the 5 prospective blind test subjects showed excellent agreement with GA-3 glucometer capillary blood glucose reference values. The system achieved a Mean Absolute Error (MAE) of 0.58 mmol/L, with 3 subjects showing prediction errors within 0.4 mmol/L. Although individual variations exist due to differences in contact impedance, skin microcirculation, and injection site, the cross-modal PLV coupling algorithm demonstrates strong robustness, maintaining prediction accuracy within clinically acceptable ranges. Clarke Error Grid (CEG) analysis confirms that all predictions fall within clinically acceptable zones (B or above), indicating that the system does not pose significant clinical risk to patients and demonstrates high clinical applicability.

The blind test validation confirmed that the hardware system and residual network algorithm effectively implement the dual-modal electro-hemodynamic feature extraction and regression prediction framework. The PLV indicator accurately reflects the nonlinear coupling strength of the autonomic nervous system regulating cardiovascular function, and the improved ResNet34-1D network demonstrates excellent generalization stability. The system achieves real-time blood glucose prediction through a GUI interface, as shown in Figures 4-2 and 4-3.

**Figure 4-2:** Real-time Blood Glucose Prediction Interface

**Figure 4-3:** Dynamic Blood Glucose Trend Display

---

## Conclusion

This research addresses the limitations of traditional invasive blood glucose monitoring methods, including trauma, skin infection risk, inability to achieve continuous dynamic tracking, and patient discomfort. The work proposes and implements a non-invasive blood glucose monitoring and prediction system based on dual-modal physiological signal fusion. The system employs the domestic GD32F303CBT6 microcontroller as the core platform, integrating a 24-bit medical-grade ECG analog front-end (ADS1292) and optical blood volume pulse sensor (MAX30102), with dedicated analog power supply design and medical-grade electrode acquisition circuits. The embedded low-level software implements high-precision temporal counting algorithms to address multi-rate sampling timing synchronization, achieving cross-interface data alignment within ±1 microsecond. Dual-modal data streams are packaged into identifiable frames and transmitted via USART1 at 115200 bps to the PC host platform.

The PC-based platform implements multi-threaded parallel reception, bit-level alignment, and dynamic framing preprocessing algorithms to eliminate frequency domain artifacts, baseline wander, and power line interference. The system extracts time-frequency features, cross-modal PLV indicators, and 50-dimensional feature vectors. The improved ResNet34-1D network performs real-time blood glucose concentration prediction, with results displayed through a dynamic GUI interface.

The system's prediction accuracy and clinical safety were comprehensively validated on the VitalDB clinical physiological signal database. Testing on 6,057 valid multi-modal synchronized samples, the system achieved a Mean Absolute Error (MAE) of 1.10 mmol/L, Root Mean Square Error (RMSE) of 1.47 mmol/L, and R² of 0.80. Clarke Error Grid (CEG) analysis shows that A+B clinically acceptable zones account for 95.4% of predictions. The research team further conducted prospective interventional clinical validation on 5 blind test subjects under standard laboratory conditions. Using GA-3 glucometer capillary blood glucose measurements as real-time reference values, the system achieved an average prediction error of 0.58 mmol/L. The system demonstrates strong generalization capability and robustness, with all hardware and algorithm indicators meeting or exceeding expectations. The system achieves real-time blood glucose prediction through a GUI interface, providing a reliable solution for smart wearable medical devices.

The proposed system offers high accuracy, strong robustness, and low cost, demonstrating excellent generalization stability and high clinical practical value. The work presents a novel pathway for daily health management, chronic disease prevention, blood glucose monitoring, and remote healthcare supervision.

---

## References

1. HYUN-HOON S, CHUL-WOO J, HEE-CHUL K, et al. VitalDB, a high-fidelity multi-parameter database of clinical recorded physiological waveforms and clinical data [J]. Scientific Data, 2022, 9(1): 249.

2. CHEN J, LI X, LIU L, et al. Non-invasive continuous blood glucose estimation using multi-modal physiological signals and deep 1D residual networks [J]. Computer Methods and Programs in Biomedicine, 2023, 231: 107421.

3. LACHAUX J P, RODRIGUEZ E, MARTINERIE J, et al. Measuring phase synchrony in brain signals [J]. Human Brain Mapping, 1999, 8(4): 194-208.

4. CLARKE W L, COX D, GONDER-FREDERICK L A, et al. Evaluating clinical accuracy of systems for self-monitoring of blood glucose [J]. Diabetes Care, 1987, 10(5): 622-628.

5. HE K, ZHANG X, REN S, et al. Deep residual learning for image recognition [C]//Proceedings of the IEEE Conference on Computer Vision and Pattern Recognition (CVPR). 2016: 770-778.
