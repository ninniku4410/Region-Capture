# Region Capture · v1.0.0

[English](../README.md) | [日本語](README_ja-JP.md) | [한국어](README_ko-KR.md) | [简体中文](README_zh-CN.md) | [繁體中文](README_zh-TW.md) | [Español](README_es-ES.md) | [Português (Brasil)](README_pt-BR.md) | [Русский](README_ru-RU.md) | [Deutsch](README_de-DE.md) | [Français](README_fr-FR.md) | [Polski](README_pl-PL.md) | [Türkçe](README_tr-TR.md) | [Bahasa Indonesia](README_id-ID.md) | [Italiano](README_it-IT.md) | [Tiếng Việt](README_vi-VN.md)

Region Capture는 OBS Studio용 무료 Windows 플러그인입니다. 화면에서 영역을 드래그하면 대상 창을 자동으로 인식하고, 창이 이동해도 선택한 부분을 따라갑니다. 창이 사라져도 바탕 화면 캡처로 자동 전환하지 않습니다.

**개발자가 확인한 환경: Windows 10 64비트, OBS Studio 32.0.4. 다른 환경은 검증되지 않았습니다.**

## 주요 기능

자동 창 인식, 이동 추적 및 선택 초기화를 지원합니다. 큰 캡처와 대기 이미지는 OBS 기본 캔버스에 맞게 비율을 유지하여 축소하며 작은 콘텐츠는 확대하지 않습니다.

## 설치 방법 (Windows 64비트)

OBS를 완전히 종료합니다. Releases에서 `Region_Capture_Manual_v1.0.0.zip`을 내려받아 압축을 풀고, `obs-region-capture` 폴더를 `C:\ProgramData\obs-studio\plugins\`에 복사합니다. `bin\64bit\obs-region-capture.dll` 및 `data\locale`의 15개 `.ini` 파일을 확인한 다음 OBS를 다시 실행합니다. 설치 프로그램이 제공된다면 `Region_Capture_Setup_v1.0.0.exe`도 사용할 수 있습니다.

## 사용 방법

OBS 소스에서 Region Capture를 추가한 후 속성을 엽니다. **화면에서 드래그하여 영역 선택** 버튼을 누르고 영역을 드래그한 뒤 녹색 체크로 확정합니다. Esc, 오른쪽 클릭 또는 취소 버튼으로 중단할 수 있습니다. **캡처 영역 선택 해제** 버튼으로 대상과 잘라내기 좌표를 초기화합니다.

## 대기 이미지

로컬 PNG/JPEG 파일을 선택합니다. 대기 이미지는 선택 전, 선택 해제 후 또는 대상 창을 닫았을 때 표시됩니다. 최소화나 일시적인 중단 시에는 투명하게 표시됩니다. OBS에서 크기와 위치를 조정하면 캡처와 별도로 저장됩니다. 이미지 설정을 해제해도 원본 파일은 삭제되지 않습니다.

## 주의 사항

데스크톱 영역 캡처 모드는 구현되지 않았습니다. OBS의 다른 디스플레이 캡처 소스는 별도로 바탕 화면을 표시할 수 있습니다. 창 제목 변경, 최소화, 일부 게임에서 캡처가 중단될 수 있습니다. 창 크기에 따라 잘라내기 영역이 비례하여 조절되지는 않습니다. 라이브 방송 전에 로컬 녹화로 확인하세요.

## 라이선스

무료 오픈 소스입니다. 소스와 GNU GPL 버전 2 라이선스 본문이 함께 제공됩니다. OBS Project 및 XSplit의 공식 제품이 아닙니다. 번역에 대한 원어민 검토를 환영합니다.


## 개발 후원

Region Capture는 후원 여부와 관계없이 모든 기능을 무료로 사용할 수 있습니다. 개발을 응원하고 싶다면 [자발적인 팁 및 후원 안내](../SUPPORT.md)를 확인해 주세요. 후원으로 추가 기능이나 우선 지원이 제공되지 않습니다.

[English reference (full documentation)](../README.md) · [LICENSE](../LICENSE)
