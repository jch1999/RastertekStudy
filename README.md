# RastertekStudy

![C++](https://img.shields.io/badge/C%2B%2B-00599C.svg?logo=c%2B%2B)
![DirectX 11](https://img.shields.io/badge/DirectX-11-107C10.svg)
![Visual Studio 2022](https://img.shields.io/badge/Visual%20Studio-2022%20(v143)-5C2D91.svg)
![Platform](https://img.shields.io/badge/platform-Windows-blue.svg)

RasterTek의 DirectX 11 튜토리얼을 **하나씩 직접 구현하며 남긴 학습 기록**입니다.
2026년 7월 28일에 시작해 지금도 이어지고 있고, 최신 커밋은 카메라를 향하는 빌보드 렌더링입니다.

- **저장소**: https://github.com/jch1999/RastertekStudy
- **학습 노트(Velog)**: [DXStudy - DirectX 11 시리즈 (31편)](https://velog.io/@elvpfhhrm) — 단계마다 무엇이 막혔고 어떻게 확인했는지 기록
- **포트폴리오**: https://jch1999.github.io/portfolio/

| 항목 | 내용 |
|---|---|
| 기간 | 2026.07.28 ~ 진행 중 |
| 커밋 | `master` 기준 37개 (이 README 갱신 커밋 포함) |
| 브랜치 | 주제별 Study 브랜치 28개 (Study1 ~ Study29, Study21 제외) |
| 환경 | C++ / DirectX 11 / HLSL / Visual Studio 2022 |
| 최신 작업 | 2026.12.17 카메라를 향하는 빌보드 렌더링 |

---

## 지금 화면에 나오는 것

`master`의 현재 씬은 **격자 바닥 위에 세워진 나무 빌보드**입니다. 두 모델 모두 조명을 쓰지 않는 `TextureShader`로 그리고, 빌보드만 알파 블렌딩을 켜서 그립니다.

| 순서 | 렌더링 대상 | 사용한 것 | 결과 |
|---|---|---|---|
| 1 | 바닥 (`data/floor.txt`) | `data/grid01.tga`, `TextureShader` | 화면에 그린 격자 바닥 |
| 2 | 빌보드 (`data/square.txt`) | `data/tree_billboard_generated.tga`, `TextureShader`, 알파 블렌딩 | 카메라를 향해 회전하는 나무 평면 |

- 카메라는 `(0, 1.5, -11)`에서 시작하고, 왼쪽·오른쪽 방향키로 X축을 따라 움직입니다(`PositionClass::MoveLeft` / `MoveRight`). 타이머의 프레임 시간에 비례해 속도가 붙고 일정 속도에서 제한됩니다.
- 빌보드 위치는 `(0, 1.5, 0)`입니다. 매 프레임 `atan2`로 Y축 회전각을 계산하고, `XMMatrixRotationY` 회전 행렬과 `XMMatrixTranslation` 이동 행렬을 결합한 월드 행렬로 그려 카메라의 좌우 이동에 따라 빌보드가 회전합니다.
- 빌보드는 `EnableAlphaBlending()`으로 알파 블렌딩을 켠 상태에서 그린 뒤 `DisableAlphaBlending()`으로 되돌립니다. 투명 배경의 나무 텍스처라 사각형 외곽이 비쳐 보입니다.
- 이전 단계의 유리·불·물 셰이더 클래스는 `ShaderManagerClass`에 남아 있지만 현재 씬에서는 호출하지 않습니다.

---

## 학습 흐름

각 단계는 `Study<n>` 브랜치로 남겨 두었고, `master`는 그 위에 계속 누적됩니다.

| 시기 | 주제 | 브랜치 | 학습 노트 |
|---|---|---|---|
| 07.28 ~ 08.05 | DX 기초 셋업, 컬러·텍스처 셰이더 삼각형 | Study1 ~ Study2 | [1일차](https://velog.io/@elvpfhhrm/DX-Study-기록-1일차), [2일차 - 텍스처링 파이프라인](https://velog.io/@elvpfhhrm/DirectX-11-텍스처링-파이프라인-구현과-트러블-슈팅) |
| 08.14 ~ 09.04 | 조명 기초 — 방향성 디퓨즈, 주변광, 스페큘러, 다중 점광원 | Study3 ~ Study7 | [디퓨즈 조명](https://velog.io/@elvpfhhrm/DirectX-11-방향성-디퓨즈-조명-구현과-셰이더-트러블-슈팅), [Ambient Lighting](https://velog.io/@elvpfhhrm/DXStudy-DirectX-11-Ambient-Lighting-적용), [Specular Lighting](https://velog.io/@elvpfhhrm/DXStudy-DirectX-11-Specular-Lighting과-반사-벡터), [여러 개의 점광원](https://velog.io/@elvpfhhrm/DXStudy-DirectX-11-여러-개의-점광원-적용하기) |
| 08.17 ~ 08.22 | 모델 파일 로딩, SRT 월드 변환 | Study4 ~ Study5 | [3D 모델 불러오기](https://velog.io/@elvpfhhrm/DXStudy-DirectX11-파일에서-3D-모델을-불러와-렌더링하기), [SRT 변환](https://velog.io/@elvpfhhrm/DXStudy-DirectX-11-SRT-변환과-두-번의-렌더링을-잘못-해석한-과정) |
| 09.13 ~ 09.29 | 2D 렌더링 — 직교 투영 비트맵, 스프라이트 애니메이션, 폰트/텍스트 | Study8 ~ Study10 | [2D 렌더링과 직교 투영](https://velog.io/@elvpfhhrm/DXStudy-DirectX-11-2D-렌더링과-직교-투영), [스프라이트 애니메이션](https://velog.io/@elvpfhhrm/DXStudy-DirectX-11-스프라이트-애니메이션과-프레임-타이머), [폰트 엔진](https://velog.io/@elvpfhhrm/DXStudy-DirectX-11-폰트-엔진과-2D-텍스트-렌더링) |
| 10.03 ~ 10.04 | FPS 카운터, DirectInput 키보드·마우스 입력 | Study11 | [FPS 카운터](https://velog.io/@elvpfhhrm/DXStudy-DirectX-11-FPS-카운터-구현), [DirectInput](https://velog.io/@elvpfhhrm/DXStudy-DirectX-11-DirectInput으로-키보드와-마우스-입력-처리하기) |
| 10.10 ~ 10.30 | 텍스처 기법 — 멀티 텍스처링, 라이트맵, 알파맵, 노멀 매핑 | Study12 ~ Study15 | [멀티 텍스처링](https://velog.io/@elvpfhhrm/DXStudy-DirectX-11-두-텍스처를-합성하는-멀티-텍스처링), [라이트맵](https://velog.io/@elvpfhhrm/DXStudy-DirectX-11-라이트맵으로-미리-계산된-명암-적용하기), [알파맵 블렌딩](https://velog.io/@elvpfhhrm/DXStudy-DirectX-11-알파맵을-이용한-텍스처-블렌딩), [노멀 매핑과 TBN](https://velog.io/@elvpfhhrm/DXStudy-DirectX-11-노멀-매핑과-TBN-좌표계-이해하기) |
| 11.04 ~ 11.18 | 스페큘러 매핑, 셰이더 매니저(파사드), 뷰 프러스텀 컬링 | Study16 ~ Study18 | [스페큘러 매핑](https://velog.io/@elvpfhhrm/DXStudy-DirectX-11스페큘러-매핑), [여러 셰이더 관리와 파사드 패턴](https://velog.io/@elvpfhhrm/DXStudy-DirectX-11여러-셰이더-관리와-파사드-패턴), [뷰 프러스텀 컬링](https://velog.io/@elvpfhhrm/DXStudy-DirectX-11-뷰-프러스텀-컬링) |
| 11.28 ~ 12.14 | 렌더 타깃 기반 효과 — Maya 모델 변환기, Render to Texture, 안개, 클립 평면, UV 애니메이션, 알파 블렌딩, 평면 반사, 물 | Study19 ~ Study26 | [Maya 모델 변환](https://velog.io/@elvpfhhrm/DXStudy-DirectX-11-Maya-모델-변환과-좌표계-이해), [Render to Texture](https://velog.io/@elvpfhhrm/DXStudy-DirectX-11-Render-to-Texture), [안개](https://velog.io/@elvpfhhrm/DXStudy-DirectX-11), [클립 평면](https://velog.io/@elvpfhhrm/DXStudy-DirectX-11-클립-평면으로-모델-잘라내기), [UV 텍스처 애니메이션](https://velog.io/@elvpfhhrm/DXStudy-DirectX-11-UV-좌표를-움직여-텍스처-애니메이션-만들기), [알파 블렌딩](https://velog.io/@elvpfhhrm/DXStudy-DirectX-11-알파-블렌딩으로-반투명-오브젝트-렌더링하기), [평면 반사와 Z 평면 거울](https://velog.io/@elvpfhhrm/DXStudy-DirectX-11-평면-반사-구현과-Z-평면-거울-만들기), [반사·굴절 수면](https://velog.io/@elvpfhhrm/DXStudy-DirectX-11-반사굴절-수면-구현하기) |
| 12.15 ~ 12.17 | 셰이더 효과 — 유리·얼음 굴절, 노이즈 기반 불꽃, 카메라를 향하는 빌보드 | Study27 ~ Study29 | [유리와 얼음의 굴절](https://velog.io/@elvpfhhrm/DXStudy-DirectX-11-유리와-얼음의-굴절-구현), [노이즈와 Perturbation을 이용한 불꽃](https://velog.io/@elvpfhhrm/DXStudy-DirectX-11-노이즈와-Perturbation을-이용한-불꽃-구현), [카메라를 따라 회전하는 빌보드](https://velog.io/@elvpfhhrm/DXStudy-DirectX-11-카메라를-따라-회전하는-빌보드-구현) |

---

## 브랜치

- `master` — 지금까지의 모든 단계가 누적된 최신 상태 (실행 기준)
- `Study1` ~ `Study29` — 주제를 마친 시점의 상태를 남긴 브랜치(28개, `Study21`은 저장소에 없음). 특정 단계의 코드를 바로 확인할 때 사용
- 같은 파일을 계속 확장하는 구조라 브랜치마다 씬과 셰이더 구성이 다릅니다. 예를 들어 `Study10`은 폰트 기반 2D 텍스트, `Study26`은 반사·굴절 수면, `Study29`는 나무 빌보드 장면입니다.

```
git log --oneline --all --decorate   # 커밋과 브랜치를 한 번에 확인
git checkout Study13                # 라이트맵 단계 코드 확인
```

---

## 빌드와 실행

**요구 사항**

- Windows 10 이상
- Visual Studio 2022 (v143 툴셋, Windows SDK 10.0)
- DirectX 11 런타임 (`d3d11.lib`, `dxgi.lib`, `d3dcompiler.lib` — `#pragma comment`로 링크)

**빌드**

1. `RastertekStudy.sln`을 연다.
2. `RastertekStudy` 프로젝트를 시작 프로젝트로 지정하고 `Debug|x64`(또는 `Release|x64`)로 빌드한다.

**실행 시 주의**

- 모델·텍스처는 `data/floor.txt`, `data/grid01.tga`처럼 **상대 경로**로 읽고, 셰이더도 `texture.vs` / `texture.ps`처럼 실행 중에 파일에서 컴파일합니다.
- 그래서 작업 디렉터리가 저장소 루트여야 합니다. Visual Studio에서 실행하면 기본값이 프로젝트 폴더이므로, `디버깅 → 작업 디렉터리`를 저장소 루트(`$(ProjectDir)`)로 지정하거나 빌드 결과 exe를 루트에 두고 실행하세요.
- 셰이더 컴파일 오류는 같은 폴더의 `shader-error.txt`에 남습니다.

---

## 폴더 구조

```text
RastertekStudy/
├── main.cpp, systemclass.*            # Win32 창 생성과 앱 실행 루프
├── applicationclass.*                 # 씬 구성(격자 바닥·나무 빌보드), 빌보드 회전 행렬 계산, 렌더 호출
├── d3dclass.*                         # 디바이스/스왑체인, 셰이더 컴파일, 알파 블렌딩 상태
├── cameraclass.*                      # 뷰/투영, 반사용 뷰 행렬(RenderReflection)
├── shadermanagerclass.*               # 셰이더 파사드 — 씬은 셰이더를 직접 알지 않음
├── *shaderclass.*                     # 셰이더별 래퍼 (텍스처·조명·노멀맵·스펙큘러·안개·클립·반사·굴절·물·유리·불 등)
├── *.vs / *.ps                        # HLSL 셰이더 (실행 중 컴파일)
├── modelclass.*, modellistclass.*     # 모델 로딩과 인스턴스 목록
├── textureclass.*, bitmapclass.*, spriteclass.*, fontclass.*, textclass.*
├── rendertextureclass.*, displayplaneclass.*   # 렌더 타깃과 화면 표시용 평면
├── positionclass.*                    # 타이머 기반 카메라 좌우 이동
├── frustumclass.*, timerclass.*, fpsclass.*, inputclass.*
├── ModelConverter/                    # Maya(.obj) → RasterTek 모델(.txt) 변환 콘솔 프로그램
└── data/                              # 모델(.txt)과 텍스처(.tga) 리소스
```

### ModelConverter

Maya에서 내보낸 `.obj`를 이 프로젝트의 `ModelClass`가 읽는 `.txt` 형식으로 바꾸는 별도 콘솔 프로젝트입니다.

- 정점·텍스처 좌표·노멀·면 인덱스를 읽어 `model.txt`로 출력
- Maya의 오른손 좌표계를 DirectX의 왼손 좌표계로 변환
- `.obj`의 인덱스가 1부터 시작하는 점을 0부터로 맞춰 출력
- 결과 `model.txt`를 `data/`에 넣고 `ModelClass`로 로드

---

## 참고

- RasterTek DirectX 11 튜토리얼 — http://www.rastertek.com/tutdx11.html
- 학습 노트 — https://velog.io/@elvpfhhrm (`DXStudy - DirectX 11` 시리즈)
- 포트폴리오 — https://jch1999.github.io/portfolio/

> RasterTek 튜토리얼의 구조를 따라가며 직접 구현·수정한 학습 기록입니다. 단계별 시행착오는 Velog에, 결과 코드는 이 저장소의 브랜치에 남겨 두었습니다.
