# Mã nguồn và cách tổ chức

Game nằm trọn trong `src/`, chia thành sáu module và file `main.cpp`. `main.cpp` điều khiển, `board` và `game` giữ luật chơi, `render`, `input` và `sound` làm việc với terminal và hệ điều hành.

Tài liệu này trả lời: file nào làm gì, module nào gọi module nào, và muốn sửa một tính năng thì mở file nào. Chi tiết từng phần nằm ở [Thiết kế logic lõi](./core-design.md) và [Giao diện, điều khiển](./ui-controls.md).

## Cây thư mục

```
.
├── src/              mã nguồn của game
├── tests/            kiểm thử tự động và danh sách ca kiểm thử
├── docs/             tài liệu (.md để đọc trên GitHub, .tex để ghép báo cáo)
│   └── images/       ảnh chụp các màn hình
├── .github/          mẫu pull request
├── Makefile          lệnh build và kiểm thử
├── README.md         cách cài, chạy, phím, luật chơi
├── SPEC.md           đặc tả bản mẫu SDL3 ban đầu
└── Board.cpp         mã bản mẫu SDL3 ban đầu
```

`SPEC.md` và `Board.cpp` là bản mẫu cửa sổ đồ họa làm trước bản terminal. `Makefile` không build hai file này và game hiện tại không dùng chúng.

## Các module

| Module | Trách nhiệm | Hàm hoặc lớp chính |
|---|---|---|
| `main.cpp` | Vòng lặp game, chuyển màn hình, xử lý phím, chọn âm thanh | `main`, `afterLock`, `quitGame`, `onSignal` |
| `board` | Bảng 10×20, khối đang rơi, va chạm, xoay, túi 7 khối, giữ khối, xóa hàng | `fits`, `spawn`, `rotate`, `hold`, `dropDistance`, `clearRows` |
| `blocks` | Hình dạng và cách xoay của từng loại khối | `Block`, `IBlock`, `OBlock`, `makeBlock` |
| `game` | Điểm, level, điểm cao, khóa khối, bước rơi, kết thúc ván | `resetGame`, `stepDown`, `hardDrop`, `lockPiece` |
| `render` | Ghép khung hình bằng mã ANSI rồi ghi ra terminal | `drawStart`, `drawHelp`, `drawGame`, `flashBoard` |
| `input` | Chế độ đọc phím của terminal, giải mã phím mũi tên, kích thước cửa sổ | `startInput`, `stopInput`, `readKey`, `terminalSize` |
| `sound` | Tạo file WAV lúc khởi động, phát nhạc và hiệu ứng | `initSound`, `playSfx`, `startMusic`, `toggleMute` |

Mỗi module có một file `.h` khai báo phần dùng chung và một file `.cpp` chứa phần cài đặt. Hàm chỉ dùng nội bộ ở `render.cpp` và `sound.cpp` nằm trong `namespace` ẩn danh.

## Quan hệ giữa các module

Mũi tên `A --> B` nghĩa là A gọi hàm hoặc đọc dữ liệu của B.

```mermaid
flowchart TD
    main[main.cpp] --> render
    main --> game
    main --> board
    main --> input
    main --> sound
    render --> game
    render --> board
    render --> blocks
    render --> input
    render --> sound
    game --> board
    board <--> blocks
```

- `board`, `blocks` và `game` không gọi `render`, `input` hay `sound`. Nhờ vậy kiểm thử logic chạy được mà không cần terminal.
- `render` chỉ đọc trạng thái. Nó hỏi `input` kích thước cửa sổ và hỏi `sound` đang bật hay tắt tiếng.
- `board` và `blocks` phụ thuộc hai chiều: `board` tạo khối bằng `makeBlock`, còn `Block` lấy hình gốc từ mảng `shapes` trong `board.cpp`.

## Lớp Block

```mermaid
classDiagram
    class Block {
        #int kind
        #int shape[4][4]
        +type() int
        +cell(i, j) int
        +copyTo(out) void
        +rotate() void
        #size() int
    }
    class IBlock {
        #size() int
    }
    class OBlock {
        +rotate() void
    }
    Block <|-- IBlock
    Block <|-- OBlock
```

- `rotate()` và `size()` là hàm ảo. `Block` xoay trong khung 3×3, `IBlock` đổi khung thành 4×4, `OBlock` không xoay.
- `makeBlock(type)` trả `IBlock` cho loại 0, `OBlock` cho loại 1, `Block` cho các loại 2–6.
- `board.cpp` giữ khối đang rơi trong `std::unique_ptr<Block>`. Sau mỗi lần tạo hoặc xoay thành công, hình được chép sang mảng `cur`; các phần khác chỉ đọc `cur`.

## Trạng thái nằm ở đâu

| Dữ liệu | Nơi giữ |
|---|---|
| Bảng, khối đang rơi, vị trí, khối giữ, túi khối | Biến toàn cục trong `board.cpp` |
| Điểm, level, số hàng, điểm cao, cờ `gameOver` | Biến toàn cục trong `game.cpp` |
| Màn hình hiện tại, mục menu đang chọn, mốc thời gian rơi | Biến cục bộ trong `main()` |
| Cấu hình terminal ban đầu | `input.cpp`, trả lại khi thoát |
| Điểm cao lưu lâu dài | `highscore.txt` trong thư mục chạy game |
| File âm thanh | Thư mục tạm `terris-sounds-<uid>` |

## Luồng xử lý một phím

Ví dụ khi người chơi bấm `Space` để thả nhanh:

```mermaid
sequenceDiagram
    participant M as main
    participant I as input
    participant G as game
    participant B as board
    participant S as sound
    participant R as render
    M->>I: readKey()
    I-->>M: phím Space
    M->>S: playSfx(SFX_DROP)
    M->>G: hardDrop()
    G->>B: dropDistance()
    G->>G: cộng điểm thả, lockPiece()
    G->>B: clearRows()
    G->>B: spawn()
    G-->>M: số hàng đã xóa
    M->>S: âm thanh khóa khối hoặc xóa hàng
    M->>R: drawGame()
    R->>B: đọc board, cur, px, py
    R->>G: đọc score, level
```

Vòng lặp chính và sơ đồ chuyển màn hình có ở [Giao diện, điều khiển](./ui-controls.md).

## Build và kiểm thử

| Lệnh | Việc làm |
|---|---|
| `make` | Biên dịch `src/*.cpp` thành file chạy `tetris` |
| `make test` | Chạy `tests/test_tetris.cpp`: logic của `board`, `blocks`, `game` |
| `make test-launcher` | Chạy `tests/test_launcher.py`: mở, thoát game và trả lại cấu hình terminal |
| `python3 tests/test_terminal.py` | Chạy game trong terminal giả lập: hiển thị, phím mũi tên, thoát. Cần `make` trước |
| `make clean` | Xóa file build |

`make test` liên kết mọi module trừ `main.cpp`, vì file kiểm thử có hàm `main` riêng.

## Muốn sửa thì mở file nào

| Việc cần sửa | File |
|---|---|
| Hình khối, màu khối | `shapes`, `colors` trong `src/board.cpp` |
| Cách xoay của một loại khối | `src/blocks.cpp` |
| Dịch khối khi xoay sát tường | `rotate()` trong `src/board.cpp` |
| Cách tính điểm, level, tốc độ rơi | `calcLineScore`, `calcLevel`, `getDropTicks` trong `src/game.cpp` |
| Thời gian chờ trước khi khóa khối | `LOCK_DELAY_MS`, `MAX_LOCK_RESETS` trong `src/game.h` |
| Phím điều khiển | Vòng lặp trong `src/main.cpp`; phím đặc biệt mới thì thêm vào `src/input.h` và `readKey()` |
| Bố cục, màu giao diện | `src/render.cpp` |
| Nhạc, hiệu ứng âm thanh | `makeMusic`, `makeSfx` trong `src/sound.cpp` |

Khi thêm module mới: tạo cặp `.h`, `.cpp` trong `src/` rồi thêm file `.o` vào biến `OBJ` trong `Makefile`.
