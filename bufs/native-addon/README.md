# BUFS native Hancom add-on

Python 실행 없이 한글 UserAction DLL 안에서 표 설정, 표 자동화, Markdown 표 변환을 실행하는 시험 구현이다. 기존 사용자 설정 폴더의 table-presets.json과 table-settings.json을 읽는다. 기존에 선택된 표 설정을 사용하며 다른 표 프리셋 데이터는 보존한다. 동시에 기존 Editor에서 같은 설정을 편집하지 않는다.

`./build.ps1`로 x86 DLL을 빌드한다. Visual Studio 2022 C++ Build Tools, MFC, Windows SDK가 필요하다. 기본 출력은 `bufs/native-addon/release/HwpUserAction.dll`이다.

기존 BUFS 시험 추가 기능은 사용 안 함으로 바꾸고 새 DLL을 한글의 COM 추가 기능으로 등록한 뒤 한글을 다시 시작한다. 문서마당이 표시되면 문서를 먼저 열고 BUFS 탭을 사용한다. 처음에는 복사한 문서에서 확인한다.

프리셋 메뉴는 최대 16개 항목을 표시한다. 설정 창은 기본 설정, 제목셀, 선 프리셋, 색상 프리셋, 캡션 설정 탭을 제공한다. 캡션 설정은 저장되지만 네이티브 캡션 실행 기능은 아직 연결되지 않았다. 기존 프리셋에 이름은 같지만 값이 다른 색상이나 선이 있다면 공통 라이브러리로의 이관 시 차이가 자동 복원되지 않는다.

Markdown 변환 전 원문을 Windows 임시 폴더의 UTF-8 파일로 백업한다. 변환이 중단되면 안내된 복구 파일과 한글의 실행 취소를 사용한다.

`Objects`, `Image`, UserAction 인터페이스/리소스 기반은 한컴 개발자 포럼의 HncUserAction.zip 공개 예제에서 가져왔다: https://forum.developer.hancom.com/t/addon-useraction/1348 . 새 표 처리와 설정 코드는 native_tables.cpp, native_presets.cpp, 리본 구성은 UserActions.cpp에 있다. 예제의 라이선스/재배포 조건은 상용 배포 전에 별도 확인해야 한다.

제목행은 현재 첫 행만 지원하며, Markdown 셀 내부 서식은 일반 텍스트로 삽입한다.
