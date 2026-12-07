# Region Capture · v1.0.0

[English](../README.md) | [日本語](README_ja-JP.md) | [한국어](README_ko-KR.md) | [简体中文](README_zh-CN.md) | [繁體中文](README_zh-TW.md) | [Español](README_es-ES.md) | [Português (Brasil)](README_pt-BR.md) | [Русский](README_ru-RU.md) | [Deutsch](README_de-DE.md) | [Français](README_fr-FR.md) | [Polski](README_pl-PL.md) | [Türkçe](README_tr-TR.md) | [Bahasa Indonesia](README_id-ID.md) | [Italiano](README_it-IT.md) | [Tiếng Việt](README_vi-VN.md)

Region Capture는 OBS Studio용 무료 Windows 플러그인입니다. 화면에서 영역을 드래그하면 대상 창을 자동으로 인식하고, 창이 이동해도 선택한 부분을 따라갑니다. 창이 사라져도 바탕 화면 캡처로 자동 전환하지 않습니다.

**개발자가 확인한 환경: Windows 10 64비트, OBS Studio 32.0.4. 다른 환경은 검증되지 않았습니다.**

## 주요 기능

자동 창 인식, 이동 추적 및 선택 초기화를 지원합니다. 큰 캡처와 대기 이미지는 OBS 기본 캔버스에 맞게 비율을 유지하여 축소하며 작은 콘텐츠는 확대하지 않습니다.

## 설치 방법 (Windows 64비트)

OBS를 완전히 종료합니다. Releases에서 `Region_Capture_Manual_v1.0.0.zip`을 내려받아 압축을 풀고, `obs-region-capture` 폴더를 `C:\ProgramData\obs-studio\plugins\`에 복사합니다. `bin\64bit\obs-region-capture.dll` 및 `data\locale`의 15개 `.ini` 파일을 확인한 다음 OBS를 다시 실행합니다. 설치 프로그램이 제공된다면 `Region_Capture_Setup_v1.0.0.exe`도 사용할 수 있습니다.

**요구 사항:** OBS Studio 32 이상(64비트). 이전 버전의 OBS에서는 플러그인을 불러올 수 없습니다.

**SmartScreen:** 설치 프로그램과 DLL에는 코드 서명이 없어 Windows SmartScreen 경고가 표시될 수 있습니다. 반드시 공식 GitHub Releases에서 내려받고 `SHA256SUMS.txt`의 SHA256 값과 비교하세요.

**제거:** 설치 프로그램 버전은 OBS를 종료한 뒤 Windows 설정 > 앱에서 "Region Capture (OBS Plugin)"을 제거합니다. 수동 ZIP 버전은 OBS를 종료한 뒤 `C:\ProgramData\obs-studio\plugins\obs-region-capture` 폴더를 삭제합니다. Region Capture 폴더만 삭제되며 OBS 본체, 다른 플러그인, 장면 컬렉션에는 영향이 없습니다.

## 사용 방법

OBS 소스에서 Region Capture를 추가한 후 속성을 엽니다. **화면에서 드래그하여 영역 선택** 버튼을 누르고 영역을 드래그한 뒤 녹색 체크로 확정합니다. Esc, 오른쪽 클릭 또는 취소 버튼으로 중단할 수 있습니다. **캡처 영역 선택 해제** 버튼으로 대상과 잘라내기 좌표를 초기화합니다.

## 대기 이미지

로컬 PNG/JPEG 파일을 선택합니다. 대기 이미지는 선택 전, 선택 해제 후, 대상 창이 최소화된 동안 또는 대상 창을 닫았을 때 표시됩니다. 일시적인 중단 시에는 투명하게 표시됩니다. OBS에서 크기와 위치를 조정하면 캡처와 별도로 저장됩니다. 이미지 설정을 해제해도 원본 파일은 삭제되지 않습니다.

## 주의 사항

데스크톱 영역 캡처 모드는 구현되지 않았습니다. OBS의 다른 디스플레이 캡처 소스는 별도로 바탕 화면을 표시할 수 있습니다. 창 제목 변경, 최소화, 일부 게임에서 캡처가 중단될 수 있습니다. 창 크기에 따라 잘라내기 영역이 비례하여 조절되지는 않습니다. 라이브 방송 전에 로컬 녹화로 확인하세요.

- **재시작 후:** 대상 창을 연 채 OBS만 재시작하면 캡처가 다시 시작됩니다. 대상 앱이나 Windows를 재시작하면 자동으로 복원되지 않으며(대기 이미지 또는 투명) 영역을 다시 선택해야 합니다. 다른 창이 대신 표시되는 일은 없습니다.
- **같은 제목의 창:** OBS는 창을 고유 번호가 아닌 제목·클래스·실행 파일 이름으로 찾습니다. 완전히 같은 제목의 창이 하나 더 열려 있으면 선택을 거부하거나, 창이 하나만 남을 때까지 투명하게 출력합니다. 숨겨져 있는 동안에는 소스 속성 맨 위에 해결 방법이 적힌 경고가 표시됩니다.
- 다른 가상 데스크톱에 있는 창 등 화면에 표시되지 않은 창은 선택할 수 없습니다.
- **캡처 방식:** 게임 등이 검게 보이면 소스 속성의 캡처 방식을 WGC로 설정하세요. 자동에서도 브라우저(Chrome, Edge, Firefox)와 Office에는 WGC가 사용됩니다. Windows 버전에 따라 WGC 사용 중 대상 창 주위에 노란 테두리가 표시될 수 있습니다(Windows 동작). 기존 창/게임 캡처 소스를 재사용하면 그 소스의 방식이 사용됩니다.
- **오디오는 캡처하지 않습니다.** 필요하면 OBS 오디오 소스(예: 애플리케이션 오디오 캡처)를 따로 추가하세요.
- **커서 캡처** 설정은 Region Capture가 재사용하는 기존 게임/창 캡처 소스의 커서 설정도 변경하며, Region Capture를 삭제한 후에도 유지됩니다.
- 모든 모니터를 둘러싼 영역이 4,000만 픽셀을 넘으면 영역을 선택할 수 없습니다.

## 라이선스

무료 오픈 소스입니다. 소스와 GNU GPL 버전 2 라이선스 본문이 함께 제공됩니다. OBS Project의 공식 제품이 아닙니다. 번역에 대한 원어민 검토를 환영합니다.

Copyright (C) 2026 ninniku4410. GNU GPL 버전 2 또는 (선택에 따라) 이후 버전으로 배포되며 보증은 없습니다. 모든 배포 패키지에는 빌드·패키징 스크립트와 설치 프로그램 스크립트(`installer.iss`)를 포함한 소스 코드 전체가 들어 있습니다. 외부 구성 요소는 OBS Studio의 libobs(GPL-2.0-or-later)와 Microsoft Visual C++ 런타임뿐이며, 설치 프로그램은 Inno Setup으로 만들었습니다.


## 개발 후원

Region Capture는 후원 여부와 관계없이 모든 기능을 무료로 사용할 수 있습니다. 개발을 응원하고 싶다면 [자발적인 팁 및 후원 안내](../SUPPORT.md)를 확인해 주세요. 후원으로 추가 기능이나 우선 지원이 제공되지 않습니다.

[English reference (full documentation)](../README.md) · [LICENSE](../LICENSE)
