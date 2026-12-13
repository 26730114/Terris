# Phần báo cáo kiểm thử — Đồ án Game Tetris (`[E8-S3]`)

- **Học phần:** SS004 – Kỹ năng nghề nghiệp (Lớp `SS004.G11.CN1.CNTT`)
- **Nhóm:** Nhóm 01 — Đề tài Game Tetris (C++, Terminal)
- **Hạng mục báo cáo cuối:** `[E8-S3] Viết phần kiểm thử`
- **Phụ trách chính:** Nguyễn Quang Nhân (`26730120`) · **Người phụ / Duyệt chéo:** Đoàn Bảo Duy (`26730098`), Trần Minh Mẫn (`26730114`)
- **Phiên bản mã nguồn đối chiếu:** Bản tích hợp `v1.0-rc` (mã nguồn tách module trong `src/`, ngày `11/12/2026`)

---

## 1. Phương pháp và môi trường kiểm thử

Để đảm bảo chất lượng mã nguồn trong quá trình làm việc nhóm song song trên GitHub và theo dõi tiến độ minh bạch trên Trello, nhóm áp dụng kết hợp hai hình thức kiểm thử:

1. **Kiểm thử tự động mức đơn vị và tích hợp (`tests/test_tetris.cpp`):**
   - Bộ kiểm thử include các header `src/board.h`, `src/blocks.h`, `src/game.h` và liên kết với các module `src/*.o` (trừ `main.o`), kiểm tra logic game cùng việc sao chép shape, xoay đa hình T/O/I và factory của `Block` bằng `assert`. Kết quả dự kiến của `make test` sau khi chạy là `ALL_TETRIS_TESTS_PASSED (22/22)`; lần xác minh hiện tại chưa chạy được vì môi trường không có `make`.
   - Đường dẫn tệp điểm cao `HIGHSCORE_FILE` được chuyển hướng sang tệp tạm `/tmp/terris_test_highscore.txt` và tự động dọn sạch khi kết thúc để quá trình chạy test hoàn toàn độc lập, lặp lại được và không sinh tệp phụ trong cây thư mục nguồn.
   - `Makefile` biên dịch với cờ cảnh báo nghiêm ngặt `-std=c++17 -Wall -Wextra` trên môi trường POSIX (macOS / Linux terminal).

2. **Kiểm thử hộp đen theo danh mục yêu cầu và đối chiếu Trello (`tests/TEST_CASES.md`):**
   - Danh sách 21 ca kiểm thử (`TC-01` đến `TC-21`) được xây dựng bao phủ các chức năng hiện có, gồm các ca class `Block` thuộc `E3-S5`, đồng thời gắn mã thẻ Story tương ứng trên bảng Trello (`E3`, `E4`, `E5`, `E6`).
   - Mỗi ca kiểm thử ghi nhận rõ điều kiện đầu vào, kết quả mong đợi, kết quả thực tế và kết luận **Đạt / Không đạt** khớp với trạng thái thực tế của từng thẻ trên Trello.

---

## 2. Danh sách ca kiểm thử và kết quả thực thi

Bảng dưới đây tổng hợp 21 ca kiểm thử đã thiết lập. Các ca `TC-19`–`TC-21` đã được thêm nhưng chưa xác minh bằng thực thi trong môi trường hiện tại:

| Mã ca | Thẻ Trello | Chức năng kiểm thử | Điều kiện / Thao tác | Kết quả mong đợi | Kết quả thực tế trên `main` | Kết quả |
|---|---|---|---|---|---|---|
| `TC-01` | `E3-S1`, `E3-S2` | Biên bảng 10×20 và va chạm khối (`fits`) | Đặt khối O tại biên trái (`x=-1`), biên phải (`x=9`), đáy (`y=19`) và đè lên ô đã có gạch (`board[5][5]=1`) | Trả về `false` ở mọi vị trí vượt biên/đè gạch; trả về `true` ở vùng trống hợp lệ | Khớp hoàn toàn qua kiểm thử tự động | **Đạt** |
| `TC-02` | `E3-S2` | Xoay khối 90° và chặn xoay khi mọi vị trí dịch tường đều vướng (`rotate`) | Xoay khối T ở vùng trống; xoay khối I nằm ngang khi các cột `0..4` bị vật cản chặn | Khối T xoay sang hướng mới; khối I giữ nguyên trạng thái cũ khi bị chặn hoàn toàn | Khớp hoàn toàn qua kiểm thử tự động | **Đạt** |
| `TC-03` | `E3-S3` | Khóa khối và xóa 1 hàng đơn (`lockPiece`) | Lấp đầy hàng `19`, đặt 1 ô lẻ ở hàng `18`, khóa khối ở đỉnh bảng | Xóa hàng đáy, dồn hàng `18` xuống hàng `19`, `totalLines=1`, cộng `100` điểm | Khớp hoàn toàn qua kiểm thử tự động | **Đạt** |
| `TC-04` | `E3-S3` | Xóa 4 hàng liên tiếp — Tetris (`lockPiece`) | Lấp đầy 4 hàng đáy (`16..19`) ở `level=1` rồi khóa khối | Xóa sạch 4 hàng, `totalLines=4`, cộng `800` điểm | Khớp hoàn toàn qua kiểm thử tự động | **Đạt** |
| `TC-05` | `E5-S1` | Quy đổi điểm xóa 1–4 hàng theo cấp độ (`calcLineScore`) | Truyền số hàng `-1, 0, 1, 2, 3, 4, 5` tại `level=2` | Trả về `0, 0, 200, 600, 1000, 1600, 1600` đúng bảng điểm Guideline đã thống nhất | Khớp hoàn toàn qua kiểm thử tự động | **Đạt** |
| `TC-06` | `E5-S1` | Cộng điểm rơi chậm và thả nhanh (`addDropScore`) | Thử `cells = 0`, `-2`; rơi chậm `3` ô (`+1/ô`); thả nhanh `5` ô (`+2/ô`) | Bỏ qua giá trị `<= 0`; tổng điểm tăng `3 + 10 = 13` | Khớp hoàn toàn qua kiểm thử tự động | **Đạt** |
| `TC-07` | `E5-S2` | Tăng cấp độ mỗi 10 hàng và tốc độ rơi (`calcLevel`, `getDropTicks`) | Kiểm tra tại `0, 9, 10, 25` hàng và tốc độ rơi ở `level = 1, 5, 9, 15` | `level` đạt `1, 1, 2, 3`; số nhịp rơi giảm từ `10` xuống `6`, `2` và giữ sàn an toàn `2` ở level cao | Khớp hoàn toàn qua kiểm thử tự động | **Đạt** |
| `TC-08` | `E5-S3` | Phát hiện điều kiện thua — Top out (`spawn`) | Lấp đầy 2 hàng đỉnh bảng (`y=0, 1`) rồi gọi `spawn()` | `spawn()` trả về `false`, bật cờ `gameOver = true` | Khớp hoàn toàn qua kiểm thử tự động | **Đạt** |
| `TC-09` | `E5-S3` | Chơi lại và đặt lại toàn bộ trạng thái (`resetGame`) | Giả lập ván thua (`score=999, level=4, totalLines=35, gameOver=true`), gọi `resetGame()` | Bảng 10×20 về `0`, `score=0, level=1, totalLines=0, gameOver=false`, sinh khối mới hợp lệ | Khớp hoàn toàn qua kiểm thử tự động | **Đạt** |
| `TC-10` | `E4-S3` | Ô Tiếp theo (`Next`) và ô Giữ (`Hold`) | Xem trước khối kế tiếp; nhấn phím `Hold` 2 lần trong cùng một lượt rơi | Hiển thị đúng khối sắp ra; chỉ cho phép đổi `Hold` tối đa 1 lần/lượt | Khớp hoàn toàn qua kiểm thử tự động: `hold()` lần 1 cất khối và lấy đúng khối `Next`, lần 2 trong cùng lượt bị bỏ qua, lượt sau đổi được; ô `NEXT`/`HOLD` hiển thị trên khung bên | **Đạt** |
| `TC-11` | `E5-S4` | Lưu/đọc điểm cao bền vững và chịu lỗi tệp (`highscore.txt`) | Lưu điểm `1250`, thử điểm thấp hơn `400`; đọc tệp thiếu, tệp rỗng, chuỗi lỗi `"500abc"`, số âm `"-250"`, số tràn `"999999999999"` | Giữ kỷ lục `1250`; các tệp thiếu/rỗng/hỏng/âm trả về `0` không văng ngoại lệ; số tràn kẹp ở `2147483647` | Khớp hoàn toàn qua kiểm thử tự động (sau khi gộp PR `#4`) | **Đạt** |
| `TC-12` | `E3-S1` | Khởi tạo bảng, truy vấn ô và 7 khối kèm mã màu (`initBoard`, `getCell`, `colors`) | Ghi/đọc ô hợp lệ và ngoài biên; gọi `initBoard()`; đếm số ô và đối chiếu 7 mã màu; khóa khối T (`curType=2`) | Ngoài bảng trả `-1`; mỗi khối đúng 4 ô, 7 mã màu phân biệt; ô khóa lưu `curType + 1` | Khớp hoàn toàn qua kiểm thử tự động (PR `#6`) | **Đạt** |
| `TC-13` | `E3-S2` | Dịch tường (`wall kick`) và bất biến xoay khối O (`rotate`) | Xoay khối O tại `(4,4)`; xoay khối I đứng sát tường phải (`px=7`) và tường trái (`px=-2`) | Khối O không bị lệch vị trí; khối I tự dịch vào trong bảng (`px=6`, `px=0`) và xoay hợp lệ | Khớp hoàn toàn qua kiểm thử tự động (PR `#6`) | **Đạt** |
| `TC-14` | `E3-S2` | Tính khoảng thả (`dropDistance`) | Đặt khối O tại đỉnh bảng trống, khi có vật cản ở hàng `10` và khi chạm sát vật cản (`py=8`) | Trả về lần lượt `18` (`H-2`), `8` và `0` | Khớp hoàn toàn qua kiểm thử tự động (PR `#6`) | **Đạt** |
| `TC-15` | `E3-S3` | Giá trị trả về số hàng xóa và xóa hàng không liên tiếp (`lockPiece`) | Lấp đầy 2 hàng không liên tiếp (`H-1`, `H-3`), đặt ô lẻ ở `H-2`; khóa khối khi không có hàng đầy | Trả về `2`, xóa đúng 2 hàng đầy và dồn hàng lẻ xuống đúng 2 bậc; trả về `0` khi không xóa hàng | Khớp hoàn toàn qua kiểm thử tự động (PR `#6`) | **Đạt** |
| `TC-16` | `E3-S4` | Bộ sinh khối túi 7 (`7-bag`) | Sinh liên tiếp 14 khối và thống kê phân bố 7 hình Tetromino | Mỗi túi 7 khối liên tiếp có đủ `I, O, T, S, Z, J, L` không trùng lặp | Khớp hoàn toàn qua kiểm thử tự động: 3 túi liên tiếp mỗi túi đủ 7 loại, `peekNext()` trả đúng khối sẽ ra, `resetGame()` bắt đầu túi mới (PR `#11`) | **Đạt** |
| `TC-17` | `E4-S1`, `E4-S2`, `E4-S4` | Nhận phím không chặn, vẽ màu ANSI, khối bóng (`Ghost`) & phím `Hard drop` | Điều khiển phím trực tiếp không cần `Enter`, thoát game khôi phục terminal; kiểm tra vẽ 7 màu ANSI, bóng khối và phím `Space` | Phím phản hồi tức thì, terminal về `stty sane`; hiển thị đủ 7 màu ANSI, khối bóng và thả nhanh | Chơi thử qua pseudo-terminal: phím phản hồi ngay nhờ termios, thoát bằng `q`/Ctrl-C trả terminal về như cũ; 7 màu 256-color, vẽ đè không nhấp nháy; khối bóng đúng vị trí; `Space` thả, khóa ngay và cộng `+2/ô` (tự động) | **Đạt** |
| `TC-18` | `E6-S1`, `E6-S2`, `E6-S3` | Màn hình bắt đầu, hướng dẫn, tạm dừng và kết thúc | Mở menu bắt đầu/hướng dẫn, bấm phím tạm dừng khi đang chơi và kiểm tra màn hình kết thúc | Điều hướng được menu; tạm dừng giữ nguyên vị trí khối; màn hình kết thúc hiển thị đủ thông số và cho chơi lại | Chơi thử qua pseudo-terminal: menu Play/How to play/Quit chọn bằng mũi tên + `Enter`; `p`/`Esc` tạm dừng, khối không rơi, Resume tiếp tục đúng trạng thái; Game Over có Play again/Quit dùng `resetGame()` | **Đạt** |
| `TC-19` | `E3-S5` | Sao chép shape và xoay khối cơ sở (`Block`) | Tạo `Block(2)`, kiểm tra ma trận đã chép, xoay T 90° rồi xoay đủ 4 lần | Ma trận khớp `shapes[2]`; phép xoay theo chiều kim đồng hồ đúng trong khung 3×3; bốn lần xoay trở về hình cũ | Đã thêm test; chưa chạy do thiếu `make` | **Chưa xác minh** |
| `TC-20` | `E3-S5` | Xoay khối O và factory | Xoay O; gọi `makeBlock(1)` | Hình O không đổi; factory trả đối tượng `OBlock` | Đã thêm test; chưa chạy do thiếu `make` | **Chưa xác minh** |
| `TC-21` | `E3-S5` | Khung xoay khối I và factory | Xoay I; kiểm tra factory cho type 0 và 2–6 | I xoay trong khung 4×4 và sau bốn lần về hình cũ; type 0 trả `IBlock`, type 2–6 trả `Block` | Đã thêm test; chưa chạy do thiếu `make` | **Chưa xác minh** |

### Thống kê tổng hợp kết quả kiểm thử (đối chiếu Trello ngày `11/12/2026`)

| Nhóm đánh giá | Số lượng ca | Tỷ lệ | Đối chiếu trạng thái Trello |
|---|---:|---:|---|
| **Đạt trước thay đổi (`TC-01`–`TC-18`)** | 18 | 100% | Kết quả lịch sử trên bản `v1.0-rc`. |
| **Chưa xác minh (`TC-19`–`TC-21`)** | 3 | -- | Đã thêm kiểm thử class `Block`; chưa chạy được do môi trường hiện tại thiếu `make`. |
| **Không đạt do chờ tích hợp** | 0 | 0,0% | Không còn thẻ chức năng nào ở cột `Cần làm`. |
| **Không đạt do lỗi hồi quy trên mã đã gộp** | 0 | 0,0% | Không phát sinh lỗi biên dịch hoặc sai lệch logic trên nhánh `main`. |

---

## 3. Các lỗi và xung đột tích hợp đã phát hiện, khắc phục

Trong quá trình phát triển song song nhiều nhánh tính năng và chạy kiểm thử tích hợp trên kho GitHub `26730114/Terris`, nhóm đã phát hiện và xử lý dứt điểm các lỗi/vấn đề kỹ thuật sau:

| Mã lỗi | Thời điểm / Nhánh phát hiện | Mô tả triệu chứng và nguyên nhân gốc | Biện pháp khắc phục và minh chứng Git | Trạng thái |
|---|---|---|---|---|
| `FIX-01` | Khi gộp song song PR `#2` (`[E5-S2]`), PR `#3` (`[E5-S3]`) và PR `#4` (`[E5-S4]`) vào `main` | **Xung đột vòng đời kết thúc ván và lưu điểm cao:** Nhánh `[E5-S4]` ban đầu thoát khỏi vòng lặp `while` khi thua để lưu và in `High Score` trước khi kết thúc chương trình, trong khi nhánh `[E5-S3]` giữ vòng lặp chạy ở trạng thái `gameOver = true` để chờ người chơi nhấn `R` (chơi lại) hoặc `Q` (thoát). Nếu gộp cơ học sẽ làm mất khả năng chơi lại hoặc bỏ sót việc ghi `highscore.txt` khi chơi nhiều ván liên tiếp. | Hợp nhất luồng trạng thái tại các commit gộp `92d9952`, `c7d2692` và `eb6101e`: gọi `updateHighScore()` ngay khi ghi điểm (`lockPiece`, `addDropScore`), khi đặt lại ván (`resetGame`) và khi nhấn `Q`, đồng thời hiển thị `High Score` trực tiếp trên HUD và dòng thông báo `Game Over`. | **Đã sửa** (Xác nhận qua `TC-09`, `TC-11`) |
| `FIX-02` | Kiểm thử biên cho `[E5-S4]` (`loadHighScore`) | **Nguy cơ văng ngoại lệ hoặc nhận điểm không hợp lệ từ tệp ngoài:** Nếu tệp `highscore.txt` chứa chữ kèm số (`"500abc"`), số âm (`"-250"`), tệp rỗng hoặc số vượt giới hạn kiểu `int` 32-bit, cách đọc luồng thông thường dễ gây lỗi hoặc làm sai lệch kỷ lục. | Cài đặt phân tích chuỗi an toàn bằng `stoll(token, &idx)` trong `loadHighScore()` (commit `2704628`): kiểm tra `idx == token.size()`, trả về `0` khi tệp thiếu/rỗng/âm/sai định dạng và kẹp trần tại `2147483647` (`INT_MAX`). | **Đã sửa** (Xác nhận qua `TC-11`) |
| `FIX-03` | Nâng cấp logic xoay và kiểm tra biên ở `[E3-S1]`, `[E3-S2]` (PR `#6`) | **Khối O bị dịch lệch tâm khi xoay ma trận `4×4` và thiếu kiểm tra biên trên `y < 0`:** Công thức xoay ma trận cố định `4×4` (`r[j][3 - i]`) làm khối O `2×2` nhảy sang cột bên phải, và xoay sát tường không tự dịch vào trong bảng. | Tính kích thước hộp bao `n × n` thực tế của từng khối trước khi xoay (`r[j][n - 1 - i]`), bổ sung dịch tường `kicks = {0, -1, 1, -2, 2}` và kiểm tra biên đầy đủ qua `getCell()` (commit `2df1b63`, `9a5688c`). | **Đã sửa** (Xác nhận qua `TC-12`, `TC-13`) |
| `FIX-04` | Hợp nhất song song PR `#6` (`feat/e3-core-logic`) và PR `#7` (`docs/e8-s3-testing-report`) | **Xung đột gộp nhánh trên `tests/test_tetris.cpp`, `tests/TEST_CASES.md` và tệp `highscore.txt` phụ sinh khi chạy test:** PR `#6` bổ sung `TC-12`–`TC-15` cùng lúc PR `#7` bổ sung kiểm thử tự động `TC-11` và cô lập tệp điểm cao; ngoài ra `TC-02` cần chặn đủ 5 cột dịch tường mới ngăn được `wall kick`. | Giải quyết xung đột gộp nhánh trên PR `#7`: giữ nguyên toàn bộ `TC-12`–`TC-15` của PR `#6`, kết hợp kiểm thử tự động `TC-11` trên tệp tạm `/tmp/terris_test_highscore.txt` (đạt `14/14` ca tự động) và chuẩn hóa ánh xạ thẻ `[E4-S3]` khớp Trello. | **Đã sửa** (PR `#7` `[E8-S3]`) |

---

## 4. Kế hoạch kiểm thử còn lại

Các ca `TC-10` và `TC-16` đã được tự động hóa trong `tests/test_tetris.cpp`; `TC-17` và `TC-18` đã chạy thử trên bản `v1.0-rc`. Phần còn lại trước ngày đóng gói báo cáo cuối (`25/12`–`27/12/2026`):

1. Nhờ 2–3 người ngoài nhóm chơi thử bản `v1.0-rc`, ghi nhận góp ý và lỗi lên Trello để xử lý trong `[E7-S4]`.
2. Chạy lại `make test` sau mỗi lần sửa lỗi để bảo đảm không có lỗi hồi quy.
