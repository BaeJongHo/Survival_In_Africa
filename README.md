# 🌍 Survival In Africa

아프리카 야생을 배경으로 한 **RPG 생존 게임**으로, **언리얼 엔진 4.25**와 **C++**로 제작했습니다.
> 1인 개발로 완성하여 **Steam**에 출시했습니다.

[![Unreal Engine](https://img.shields.io/badge/Unreal%20Engine-4.25-313131?style=flat&logo=unreal-engine)](https://www.unrealengine.com/) 
[![C++](https://img.shields.io/badge/C++-00599C?style=flat&logo=cplusplus&logoColor=white)](https://isocpp.org/) 
[![Steam](https://img.shields.io/badge/Steam-Deployed-1b2838?style=flat&logo=steam)](https://store.steampowered.com/)

---

## 📖 개요

몬스터를 사냥하고 자원을 수집하며 아이템을 제작해 점점 강해지면서 아프리카 야생에서 살아남는 게임입니다. 최종 보스인 강력한 코끼리를 처치하면 게임이 완료됩니다.

**주요 특징:**

- 3인칭 RPG 스타일 생존 게임플레이
- 피식자(Prey)와 포식자(Predator) 행동을 갖춘 다양한 몬스터 AI 생태계
- 완전한 인벤토리 및 제작 시스템
- 근접 및 원거리 공격을 지원하는 다이내믹한 전투
- 오아시스 수원 시스템을 갖춘 사실적인 아프리카 지형

---

## 🎮 게임플레이 시스템

### ⚔️ 전투 시스템

- 근접 및 원거리 무기 전투
- 자연스러운 움직임을 위한 상체/하체 애니메이션 블렌딩
- 표면 기반 발소리(잔디, 모래, 바위, 나무)
- 타격 시 카메라 셰이크로 생생한 피드백 제공

### 🤖 AI 시스템 (Behavior Tree)

- **피식자 AI** (사슴, 얼룩말, 멧돼지): 순찰 → 플레이어 감지 → 도주
- **포식자 AI** (늑대, 사자, 코뿔소): 순찰 → 플레이어 감지 → 추격 → 공격
- **보스 AI** (코끼리): 고유 공격 패턴을 갖춘 강화된 포식자 AI
- UE4 Behavior Tree, Blackboard, AI Controller로 구현

### 몬스터 계층 구조

```
Animal (베이스)
├── Prey (도망형)
│   ├── Deer (사슴)
│   ├── Zebra (얼룩말)
│   └── Pig (멧돼지)
└── Predator (공격형)
    ├── Wolf (늑대)
    ├── Lion (사자)
    └── Rhino (코뿔소)

Boss: Elephant (코끼리) — 강화된 포식자 AI
```

### 📦 인벤토리 & 제작

- ListView 기반 동적 인벤토리 UI
- 아이템 사용, 스택, 툴팁 시스템
- 레시피 기반 아이템 제작 시스템
- 물리 시뮬레이션이 적용된 아이템 드롭 시스템

### 🌍 월드

- 레이어 블렌드 머티리얼을 활용한 랜드스케이프 스컬핑
- 환경 디테일을 위한 폴리지(Foliage) 시스템
- 물/수분 메커니즘을 위한 오아시스 트리거 존
- NavMesh 기반 AI 내비게이션

### 🖥️ UI 시스템

- 타이틀 화면, HUD, 일시정지 메뉴
- 레시피가 표시되는 제작 창
- 드래그 앤 드롭 방식의 인벤토리 상호작용
- 아이템 툴팁 팝업

### 💾 저장/불러오기

- SaveGameObject 기반 데이터 영속화
- 플레이어 상태, 인벤토리, 월드 상태 보존

---

## 🛠️ 기술 스택

| 분류       | 기술                                     |
| ---------- | ---------------------------------------- |
| 엔진       | Unreal Engine 4.25                       |
| 언어       | C++                                      |
| AI         | Behavior Tree, Blackboard, AI Controller |
| UI         | UMG (Unreal Motion Graphics)             |
| 내비게이션 | NavMesh                                  |
| 애니메이션 | Animation Blueprint, Blending            |
| 버전 관리  | Git                                      |

---

## 📁 프로젝트 구조

```
Survival_In_Africa/
├── Config/                    # 엔진 & 게임 설정
├── Source/
│   └── Survival_In_Africa/
│       ├── Animal.h/cpp            # 동물 베이스 클래스
│       ├── Deer/Lion/Wolf/...      # 개별 동물 타입
│       ├── BTTask_*.h/cpp          # Behavior Tree 태스크
│       ├── BTService_*.h/cpp       # Behavior Tree 서비스
│       ├── BTDecorator_*.h/cpp     # Behavior Tree 데코레이터
│       ├── Inventory.h/cpp         # 인벤토리 시스템
│       ├── InventoryItem.h/cpp     # 아이템 로직
│       ├── DropItem.h/cpp          # 월드 드롭 아이템
│       ├── GameInfo.h/cpp          # 게임 상태 관리
│       ├── HitCameraShake.h/cpp    # 전투 카메라 효과
│       └── EndingGameMode.h/cpp    # 게임 완료 로직
└── Survival_In_Africa.uproject     # 프로젝트 파일
```

**소스 코드:** C++ 파일 138개 (헤더 69개 + 구현 69개)

---

## 🚀 시작하기

### 사전 요구 사항

- Unreal Engine 4.25
- Visual Studio 2019 이상

### 빌드

1. 저장소를 클론합니다.
2. `Survival_In_Africa.uproject`를 UE4.25로 엽니다.
3. Visual Studio 프로젝트 파일을 생성합니다.
4. 빌드 후 실행합니다.

---

## 👤 개발자

**배종호 (Bae Jongho)** — 게임 클라이언트 개발자

- 📧 이메일: <jhtop96@gmail.com>
- 📝 블로그: <https://jhtop0419.tistory.com/>
- 💼 경력: 넷마블 → 스마일게이트 RPG (로스트아크 모바일)

---

## 📝 참고

이 프로젝트는 정식 커리어를 시작하기 전 1인 인디 게임으로 개발했습니다. 콘텐츠 에셋(텍스처, 모델, 사운드)은 파일 용량 문제로 이 저장소에서 제외되었습니다. 소스 코드, 설정, 프로젝트 파일만 포함되어 있습니다.
