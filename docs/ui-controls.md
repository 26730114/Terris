# Giao diện và điều khiển [E1-S4]

Phần giao diện và điều khiển của báo cáo cuối. Bản LaTeX để ghép vào Overleaf: [`ui-controls.tex`](./ui-controls.tex).

Game chạy hoàn toàn trong terminal. Vòng lặp chính đọc phím mỗi 8 ms, cho khối rơi theo thời gian thực và chỉ vẽ lại khi có thay đổi. Màn hình được vẽ đè tại chỗ nên không nhấp nháy. Có 5 màn hình: bắt đầu, hướng dẫn, đang chơi, tạm dừng và kết thúc. Nếu tìm thấy trình phát âm thanh phù hợp, game tạo nhạc nền và hiệu ứng khi khởi động.

## Hướng dẫn nhanh cho người chơi

### Chuẩn bị và khởi động

- Game hiện hỗ trợ macOS/Linux, cần `g++` hỗ trợ C++17 và `make`. Trên Windows, có thể chạy trong môi trường Linux như WSL; chương trình dùng API terminal POSIX nên không chạy trực tiếp bằng Command Prompt.
- Dùng terminal hỗ trợ ANSI 256 màu, tối thiểu 44 cột × 23 hàng. Nếu cửa sổ nhỏ hơn, hãy phóng to cho đến khi bảng chơi xuất hiện.
- Từ thư mục gốc của dự án, biên dịch và chạy:

  ```sh
  make
  ./tetris
  ```

- Âm thanh là tùy chọn: macOS dùng `afplay`; Linux dùng `paplay` hoặc `aplay`. Không có trình phát phù hợp thì game vẫn chơi được nhưng không có âm thanh.

### Bắt đầu và chơi một ván

1. Ở menu đầu, dùng `↑`/`↓` (hoặc `w`/`s`) để chọn **Play**, rồi nhấn `Enter` hoặc `Space`. Chọn **How to play** để xem bảng phím trong game; nhấn phím bất kỳ để quay lại.
2. Điều khiển khối rơi để lấp kín hàng ngang. Mỗi hàng đầy sẽ bị xóa; tránh để các khối chồng lên đến đỉnh bảng [1].
3. Dùng **Hold** (`c`) để cất khối hoặc đổi với khối đang giữ. Mỗi khối chỉ được Hold một lần; quyền Hold được làm mới khi khối tiếp theo xuất hiện.
4. Muốn dừng tạm thời, nhấn `p` hoặc `Esc`. Chọn **Resume** để tiếp tục ván hiện tại, **Restart** để bắt đầu ván mới, hoặc **Quit** để thoát.
5. Khi xuất hiện **GAME OVER**, chọn **Play again** hoặc nhấn `Enter`/`r` để chơi lại. `Space` không xác nhận menu này nhằm tránh khởi động ván ngoài ý muốn. Điểm cao được lưu vào `highscore.txt` trong thư mục chạy game.

### Điểm và tốc độ

Các thuật ngữ điểm xóa hàng và điểm rơi được đối chiếu với tài liệu tham khảo [1][2]; các con số dưới đây là quy tắc riêng của Terris.

| Thao tác | Điểm |
|---|---:|
| Xóa 1 / 2 / 3 / 4 hàng cùng lúc | 100 / 300 / 500 / 800 × level |
| Rơi chậm bằng `↓` hoặc `s` | +1 mỗi hàng đi xuống |
| Thả nhanh bằng `Space` | +2 mỗi hàng đi xuống |

Level bắt đầu từ 1 và tăng một cấp cho mỗi hàng đã xóa. Khối tự rơi mỗi 500 ms ở level 1; tốc độ tăng dần đến mức tối đa 100 ms mỗi hàng từ level 9. Đây là quy tắc riêng của Terris; các trò chơi Tetris khác có thể dùng cách tính điểm hoặc tăng level khác nhau.

## 1. Vòng lặp game

Mỗi vòng lặp trong `src/main.cpp` làm 5 việc theo thứ tự:

```mermaid
flowchart LR
    A[Đọc hết phím đang chờ] --> B[Khối rơi 1 hàng nếu đủ thời gian]
    B --> C[Giữ nhạc nền chạy]
    C --> D[Vẽ lại nếu có thay đổi]
    D --> E[Nghỉ 8 ms]
    E --> A
```

- **Đọc phím:** `readKey()` được gọi đến khi hết phím. Mỗi phím bật cờ `dirty` để vẽ lại.
- **Trọng lực:** khi đang chơi, nếu thời gian từ lần rơi trước đạt `getDropTicks(level) × 50` ms thì gọi `stepDown()`. Ở level 1 là 500 ms, giảm 50 ms mỗi level, nhanh nhất 100 ms. Rơi chậm, thả nhanh và Hold đặt lại mốc thời gian này.
- **Trễ khóa khối:** khối chạm đáy chưa khóa ngay mà chờ 500 ms ở mọi level (`lockReady`), để người chơi kịp trượt hoặc xoay vào lỗ. Mỗi lần di chuyển ngang hoặc xoay thành công tính lại 500 ms, tối đa 15 lần cho một khối. Khi khối rơi xuống hàng thấp hơn chỗ đã chạm, 500 ms được tính lại từ đầu. Thả nhanh vẫn khóa ngay.
- **Vẽ lại:** chỉ vẽ khi cờ `dirty` bật, khi cửa sổ đổi kích thước, hoặc khi khung bảng đang nháy sáng.

## 2. Các màn hình

```mermaid
stateDiagram-v2
    [*] --> START
    START --> PLAY: Play
    START --> HELP: How to play
    HELP --> START: phím bất kỳ
    PLAY --> PAUSE: p / Esc
    PAUSE --> PLAY: Resume, p, Esc
    PAUSE --> PLAY: Restart
    PLAY --> OVER: khối mới không còn chỗ
    OVER --> PLAY: Play again, r
    START --> [*]: Quit, q
    PAUSE --> [*]: Quit, q
    OVER --> [*]: Quit, q
    PLAY --> [*]: q
```

| Màn hình | Nội dung | Thao tác |
|---|---|---|
| `START` | Tên game cỡ lớn, menu Play / How to play / Quit, điểm cao | `↑` `↓` chọn, `Enter` hoặc `Space` xác nhận |
| `HELP` | Bảng phím, luật tính điểm, tốc độ theo level | Phím bất kỳ để quay lại |
| `PLAY` | Bảng chơi, khối bóng, khung bên SCORE, LEVEL, LINES, HIGH SCORE, NEXT, HOLD | Xem bảng phím ở mục 5 |
| `PAUSE` | Bảng chơi giữ nguyên, hộp PAUSED với Resume / Restart / Quit | Khối không rơi khi tạm dừng; nhạc nền dừng |
| `OVER` | Hộp GAME OVER, dòng "New high score!" nếu phá kỷ lục, Play again / Quit | Chỉ `Enter` hoặc `r` mới bắt đầu ván mới, để lỡ tay bấm `Space` không mở ván ngay |

Chơi lại từ màn hình tạm dừng và kết thúc đều gọi `resetGame()` của phần trạng thái game.

![Màn hình bắt đầu](images/start.png)

![Màn hình hướng dẫn](images/help.png)

## 3. Luật chơi

Mục tiêu là xếp các khối rơi xuống để lấp kín hàng ngang, đồng thời tránh để chồng gạch chạm đến đỉnh bảng. Bảng chơi có 10 cột và 20 hàng; game có bảy loại khối. Khối mới xuất hiện ở phía trên, tự rơi theo thời gian và dừng khi chạm đáy hoặc một khối đã khóa. Người chơi có thể di chuyển, xoay khối trước khi nó khóa. Sau khi khóa, các hàng được lấp kín sẽ bị xóa và phần gạch phía trên dồn xuống.

- **Điểm xóa hàng:** xóa đồng thời 1, 2, 3 hoặc 4 hàng lần lượt được 100, 300, 500 hoặc 800 điểm, nhân với level tại thời điểm xóa. Rơi chậm được `+1` điểm mỗi hàng đi xuống; thả nhanh được `+2` điểm mỗi hàng.
- **Level và tốc độ:** level bắt đầu từ 1 và tăng thêm 1 sau mỗi hàng được xóa. Khối tự rơi nhanh hơn theo level: ở level 1 là mỗi 500 ms; tốc độ đạt mức tối đa 100 ms mỗi hàng từ level 9 trở đi.
- **Thứ tự khối:** các khối được rút từ túi đã xáo trộn gồm đủ bảy loại. Vì vậy, mỗi nhóm bảy khối có đủ cả bảy loại, nhưng thứ tự trong nhóm là ngẫu nhiên.
- **Giữ khối:** có thể cất khối hiện tại hoặc đổi nó với khối đang giữ. Mỗi khối đang rơi chỉ được dùng chức năng này một lần; lượt dùng lại bắt đầu khi khối kế tiếp xuất hiện.
- **Kết thúc ván:** ván kết thúc khi khối mới không thể xuất hiện ở đầu bảng. Điểm cao được lưu trong `highscore.txt`.

Các phím di chuyển, xoay, rơi và giữ khối được liệt kê trong bảng điều khiển bên dưới.

## 4. Nhận phím

Phần nhận phím nằm trong `src/input.cpp`.

- **Chế độ thô (termios):** `startInput()` tắt `ICANON` và `ECHO`, đặt `VMIN = 0`, `VTIME = 0`. Phím có tác dụng ngay, không cần Enter, không hiện chữ lên màn hình, và `read()` không chờ khi chưa có phím.
- **Phím mũi tên:** chuỗi `ESC [ A/B/C/D` (hoặc `ESC O ...`) được đổi thành lên, xuống, phải, trái. Mũi tên kèm Shift, Ctrl hoặc Alt (`ESC [ 1 ; 2 D`) được nhận như mũi tên thường. `ESC` đứng một mình là phím Esc. `Enter` nhận cả `\r` và `\n`. Chữ hoa được đổi thành chữ thường.
- **Trả lại terminal:** `stopInput()` khôi phục cài đặt termios cũ, hiện lại con trỏ và rời màn hình phụ. Hàm này được đăng ký với `atexit`, và được gọi trong bộ xử lý tín hiệu `SIGINT`, `SIGTERM`, `SIGHUP`, nên thoát bằng `q` hay Ctrl-C đều trả terminal về như cũ.

## 5. Bảng phím

| Phím | Tác dụng |
|---|---|
| `←` / `a` | Sang trái |
| `→` / `d` | Sang phải |
| `↑` / `w` / `x` | Xoay |
| `↓` / `s` | Rơi chậm, +1 điểm mỗi hàng |
| `Space` trong ván | Thả nhanh, +2 điểm mỗi hàng, khóa ngay |
| `c` | Giữ khối, mỗi khối một lần |
| `p` / `Esc` | Tạm dừng |
| `m` | Bật/tắt nhạc và âm thanh |
| `r` | Chơi lại khi đang chơi hoặc ở màn hình kết thúc |
| `q` | Thoát |

## 6. Vẽ màn hình không nhấp nháy

Phần vẽ nằm trong `src/render.cpp`.

- **Màn hình phụ và con trỏ ẩn:** khi khởi động, game chuyển sang màn hình phụ của terminal (`ESC[?1049h`) và ẩn con trỏ (`ESC[?25l`). Khi thoát, màn hình cũ của người dùng hiện lại nguyên vẹn.
- **Vẽ đè, không xóa:** mỗi khung hình đưa con trỏ về góc trên (`ESC[H`), ghi đè từng dòng, xóa phần thừa cuối dòng (`ESC[K`) và phần thừa bên dưới (`ESC[J`). Game không gọi lệnh `clear`, nên không có lúc màn hình trống.
- **Một lần ghi mỗi khung hình:** cả khung hình được ghép thành một chuỗi rồi ghi ra một lần bằng `write()`.
- **Căn giữa:** khung 44 × 23 ký tự được căn giữa theo kích thước terminal đọc bằng `ioctl(TIOCGWINSZ)`.
- **Terminal quá nhỏ:** nếu cửa sổ nhỏ hơn 44 × 23, game hiện "Terminal too small" kèm kích thước cần và kích thước hiện tại. Khi người chơi kéo to cửa sổ, game tự vẽ lại.

## 7. Bảng chơi và khung bên

- **Màu:** dùng bảng 256 màu. Mỗi khối một màu: I xanh lơ, O vàng, T tím, S xanh lá, Z đỏ, J xanh dương, L cam. Mỗi  có một vạch sáng phía trên (`▔`) để các ô cạnh nhau vẫn tách bạch.
- **Ô trống:** nền xám đậm với chấm mờ làm lưới.
- **Khối bóng:** vẽ bằng `░░` cùng màu khối, tại hàng `py + dropDistance()`, tức chỗ khối sẽ dừng nếu thả nhanh. Khối bóng không vẽ đè lên khối thật.
- **Khung bên:** tên game, SCORE, LEVEL, LINES, HIGH SCORE, ô NEXT (khối từ `peekNext()`), ô HOLD (chuyển xám và ghi "HOLD (used)" khi đã giữ trong lượt này), trạng thái âm thanh và phím tắt.
- **Nháy khung khi xóa hàng:** viền bảng nháy trắng 160 ms khi xóa 1–3 hàng, nháy vàng 260 ms khi xóa 4 hàng.

![Đang chơi: khối bóng, ô NEXT và HOLD](images/play.png)

![Tạm dừng](images/pause.png)

![Kết thúc ván, phá kỷ lục](images/game-over.png)

Các ảnh trên được dựng lại từ chính dữ liệu game ghi ra terminal khi chạy thật, không vẽ tay.

## 8. Âm thanh

Phần âm thanh nằm trong `src/sound.cpp`.

- **Tạo âm thanh khi khởi động:** nếu tìm thấy trình phát được hỗ trợ, game tự tổng hợp nhạc nền (vòng lặp khoảng 24 giây) và 10 hiệu ứng thành tệp WAV (22050 Hz, 16-bit, mono) trong thư mục tạm `terris-sounds-<uid>`. Mã nguồn không kèm tệp âm thanh nào.
- **Phát âm thanh:** dùng `afplay` trên macOS, `paplay` hoặc `aplay` trên Linux, chạy nền bằng `posix_spawn` nên không làm chậm vòng lặp. Không có trình phát nào thì game chạy im lặng.
- **Hiệu ứng:** di chuyển, xoay, thả nhanh, khóa khối, xóa hàng, xóa 4 hàng, giữ khối, lên level, chọn menu, thua. Cùng một hiệu ứng không phát lại trong vòng 35 ms để giữ phím không bị dồn tiếng.
- **Nhạc nền:** phát ở màn hình bắt đầu và khi chơi, tự phát lại khi hết bài, dừng khi tạm dừng hoặc thua, tắt hẳn khi thoát.
- **Tắt tiếng:** phím `m` bật/tắt cả nhạc và hiệu ứng, khung bên hiện `♪ on` hoặc `♪ off`.

## Tài liệu tham khảo và căn cứ

- [1] TetrisWiki, [“Tetris Guideline”](https://tetris.wiki/Tetris_Guideline), tham khảo mục tiêu trò chơi và thuật ngữ điều khiển; truy cập ngày 12/12/2026.
- [2] TetrisWiki, [“Scoring”](https://tetris.wiki/Scoring), tham khảo cách gọi điểm xóa hàng và điểm rơi; truy cập ngày 12/12/2026. Bảng điểm và quy tắc level nêu trong tài liệu này được đối chiếu với cài đặt riêng của Terris, không khẳng định mọi phiên bản Tetris đều áp dụng giống nhau.
- Các phím, menu, điểm, tốc độ và cách lưu điểm cao của Terris được đối chiếu trực tiếp với `README.md`, `src/main.cpp`, `src/game.cpp`, `src/board.cpp` và `src/render.cpp`.
