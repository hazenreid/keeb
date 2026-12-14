# Hazen Grid (Keyman)
iPhone/iPad용 3×10 격자 자판. 기존 QMK는 변경하지 않는다. BASE, LOWER, RAISE의 문자 위치를 옮긴 초기 버전.

## 빌드
Mac에서 최초 한 번, 저장소 루트에서:
```sh
brew install node
npm install -g @keymanapp/kmc@18
bash setup.sh
```
이후 터미널 어디에서든 `keebman`을 실행하면 `~/Downloads/hazen_grid.kmp`에 저장된다. 기존 파일은 빌드 성공 후 덮어쓴다. `~/.local/bin`이 PATH에 있어야 한다 (`keebuild`와 동일).

직접 빌드하려면 `bash keyman/build.sh`를 실행한다.
생성된 KMP 파일을 AirDrop 또는 iCloud Drive로 iPhone에 전송. Keyman 설정에서 파일 설치를 선택하고, iOS 설정 → 일반 → 키보드 → 키보드 → 새로운 키보드 추가에서 Keyman을 활성화.

## 기능
- BASE: 기존 영어 26자, 홈 행 Space, ^, @, 한/영 전환. 한글은 같은 영문 키에 두벌식 자모 대응.
- Shift: 한 번 입력 후 BASE 복귀. 쌍자음, ㅒ/ㅖ 지원.
- 123 / #+=: 원래 LOWER / RAISE 문자 위치. 한 번 입력 후 해당 언어 BASE 복귀. 같은 버튼을 한 번 더 누르면 즉시 고정(Lock), 고정 상태에서 ABC로 복귀. 길게 눌러 고정하는 기존 방법도 유지.
- 하단: 지구본, Shift, 123, #+=, Backspace, Enter. 숫자 층에서는 원래 Backspace/Enter 위치와 하단 Space/한영 전환.
- 시스템 탐색, ADJUST, 동적 매크로, Ctrl/Alt/Cmd, 자동완성은 미구현. 원본 키맵을 바꾸면 터치 레이아웃도 별도로 수정해야 함.

## 디자인 (v0.2)
`ios-style.css`는 Keyman의 `&KMW_EMBEDCSS`를 통해 컴파일된 JS에 포함된다. iOS 시스템 폰트, 라이트/다크 팔레트, 둥근 키캡, 하단 그림자, 기능 키 색상과 터치 피드백을 적용한다. 키 크기와 위치, 입력 규칙 및 특수 아이콘은 유지한다. iOS 기본 키보드의 시스템 Liquid Glass를 직접 사용하는 것은 아니다. 업데이트는 동일한 KMP를 다시 설치하면 된다.

## 검증
생성 시 행 너비, 키 ID 중복, 레이어 참조 검사. Keyman 컴파일 및 iPhone 입력 검증은 별도 필요. 설치 후 한글, 값, 읽어, 괜찮아, 조합 중 Backspace, 한/영 전환, 숫자/기호 원샷 복귀를 테스트할 것.

한글 규칙: [korean_dubeolsik](https://github.com/keymanapp/keyboards/tree/master/experimental/k/korean_dubeolsik), cathaylab, MIT (원본 blob 798bd59a1aeca6fb9bd952374e21505161933239). 기존 자동 레이어 전환 제거. LICENSE.md에 원본 고지 포함.
