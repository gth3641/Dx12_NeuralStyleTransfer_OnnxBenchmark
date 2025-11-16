
# Dx12 Neural Style Transfer ONNX Benchmark

DirectX 12 + ONNX Runtime + DirectML 기반의 **실시간 Neural Style Transfer(NST)** 벤치마킹 데모 프로젝트입니다.  
Fast Style Transfer, AdaIN, SANet, ReCoNet 4가지 모델을 **동일한 렌더링 환경**에서 실행하고, 프레임 타임/VRAM/화질 지표(PSNR, SSIM, LPIPS, TC, Coherence)를 측정하는 것을 목표로 합니다.

이 리포지토리는 다음 논문의 실험용 소스 코드를 정리한 것입니다.



## 1. 개요 (Overview)

- DirectX 12 기반 커스텀 렌더링 파이프라인에서
- ONNX Runtime + DirectML Execution Provider를 사용하여
- 실시간 NST 모델 4종을 **동일 조건**에서 실행/비교하는 벤치마크 프로젝트입니다.

![fig01](Samples/fig01.png)
![NST Demo](Samples/combined_layout.gif)

### 주요 목적

- 서로 다른 프레임워크·코드베이스에서 보고된 NST 성능을 **DirectML/DirectX 12 환경으로 통일**해서 비교
- 아래 기능을 지원함
  - 프레임 타임(Frame Time)
  - GPU 메모리(VRAM) 사용량
  - 화질 지표 (PSNR, SSIM, LPIPS, 영상용 지표 (Temporal Consistency, Coherence)를 비교하기 위한 프레임 별 이미지 Export 기능 제공

---

## 2. 지원 모델 (Neural Style Transfer Models)

이 프로젝트에서 사용하는 NST 모델은 다음과 같습니다.

- **Fast Style Transfer (FST)**
- **AdaIN (Adaptive Instance Normalization)**
- **SANet (Style-Attentional Network)**
- **ReCoNet (Real-time Coherent Video Style Transfer)**

---

## 3. 렌더링 / 벤치마크 환경

### 3.1 렌더링 파이프라인

- DirectX 12 기반 커스텀 렌더러
- 사전 정의된 3D 장면을 로드하고 카메라 워킹 시퀀스를 재생
- 각 프레임을 렌더 타겟 텍스처로 출력한 후, 그 텍스처를 NST ONNX 모델에 입력
- 모델 출력 결과를 후처리 패스로 스크린에 출력하거나 이미지로 덤프

### 3.2 테스트 장면 (Scenes)

논문에서 사용한 4개의 대표 3D 장면:

- **Sponza**
- **San Miguel**
- **Gallery**
- **Bedroom**

각 장면마다 고정된 카메라 경로를 사용해 프레임별 이미지를 제공합니다.  
해상도는 기본적으로 Define을 통해 설정 가능하고 가변 해상도입니다.

---

## 4. 측정 지표 (Metrics)

코드는 다음과 같은 지표를 계산/출력하는 것을 목표로 합니다.

### 4.1 성능 지표

- **Frame Time (ms)**
- **FPS**
- **GPU Memory Usage (VRAM, GB)**  
  - `nvidia-smi` 기반 피크 VRAM 기록을 사용

### 4.2 화질 지표

단일 프레임 기준:

- **PSNR (Peak Signal-to-Noise Ratio)**
- **SSIM (Structural Similarity Index Measure)**
- **LPIPS (Learned Perceptual Image Patch Similarity)**

영상(시퀀스) 기준:

- **Temporal Consistency (TC)**
  - Optical Flow 기반 워핑 후 프레임 간 차이
- **Coherence (C_edge)**
  - 에지 맵 기반 콘텐츠 구조 유지율

실제 수치 계산은 Python 스크립트(Jupyter 등)로 이루어지며,  
본 프로젝트는 **NST 결과 프레임을 동일 규칙으로 저장하는 역할**을 합니다.

---

## 5. 개발 / 실행 환경

### 5.1 필수 환경

- **OS**: Windows 11 (64-bit)
- **GPU**: DirectX 12 + DirectML 지원 GPU
- **IDE**: Visual Studio 2022 (C++ Desktop development)
- **SDK**
  - Windows 10/11 SDK
  - DirectX 12
- **라이브러리**
  - ONNX Runtime (DirectML EP 포함 빌드)
  - DirectXMath 등 기본 DX12 관련 라이브러리

---

