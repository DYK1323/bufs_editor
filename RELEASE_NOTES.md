# BUFS HWP Editor v1.0.8

Release date: 2026-09-29

## 주요 업데이트

- 한글 COM 연결 시 보이는 한글 창을 우선 선택하고, 숨겨진 COM 창은 표시한 뒤 대상 창을 기록하도록 개선했습니다.
- 문서 경로만으로 창을 특정할 수 없을 때 다른 한글 창을 잘못 활성화하지 않도록 포커스 로직을 보강했습니다.
- HWP `InsertFile` 실행 시 파일명과 유지 옵션을 파라미터셋에 명시적으로 설정해 템플릿 삽입 안정성을 높였습니다.
- 증빙 양식 템플릿을 최신 상태로 갱신했습니다.

## 설치 방법

1. 아래 배포 파일에서 `BUFS-HWP-Editor-v1.0.8.zip`을 다운로드합니다.
2. ZIP 파일의 압축을 원하는 위치에 풉니다.
3. 압축을 푼 `BUFS-HWP-Editor` 폴더 안의 `BUFS-HWP-Editor.exe`를 실행합니다.
4. 바로가기가 필요하면 같은 폴더의 `install-shortcut.ps1`을 PowerShell에서 실행합니다.

PowerShell에서 스크립트 실행이 막히는 경우, 같은 PowerShell 창에서 아래 명령을 먼저 실행한 뒤 다시 시도하세요.

```powershell
Set-ExecutionPolicy -Scope Process -ExecutionPolicy Bypass
.\install-shortcut.ps1
```

## 실행 방법

1. 한컴오피스 한글에서 편집할 문서를 먼저 엽니다.
2. `BUFS-HWP-Editor.exe`를 실행합니다.
3. 앱의 상태 탭에서 한글 연결 및 대상 문서를 확인합니다.
4. 필요한 탭에서 스타일, 표 편집, 표지/로고, 텍스트 정리 기능을 실행합니다.

Python 설치는 필요하지 않습니다. 배포 ZIP 안에 실행에 필요한 파일이 포함되어 있습니다.

## 업데이트 설치

기존 버전 사용자는 앱의 `상태` 탭에서 `업데이트 확인`을 눌러 새 버전을 받을 수 있습니다. 자동 설치가 되지 않는 환경에서는 이 릴리즈의 ZIP 파일을 직접 다운로드해 기존 설치 폴더를 새 폴더로 교체하세요.

## 검증

- `bufs\.venv\Scripts\python.exe -m unittest bufs.tests.test_cell_matrix_transforms`
- `.\build-release.ps1`

## 배포 파일

- `dist/BUFS-HWP-Editor-v1.0.8.zip`
- `dist/BUFS-HWP-Editor-v1.0.8.zip.sha256`
