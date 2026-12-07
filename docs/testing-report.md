# Phần báo cáo kiểm thử — Đồ án Game Tetris (`[E8-S3]`)

- **Học phần:** SS004 – Kỹ năng nghề nghiệp (Lớp `SS004.G11.CN1.CNTT`)
- **Nhóm:** Nhóm 01 — Đề tài Game Tetris (C++, Terminal)
- **Hạng mục báo cáo cuối:** `[E8-S3] Viết phần kiểm thử`
- **Phụ trách chính:** Nguyễn Quang Nhân (`26730120`) · **Người phụ / Duyệt chéo:** Đoàn Bảo Duy (`26730098`), Trần Minh Mẫn (`26730114`)
- **Phiên bản mã nguồn đối chiếu:** Nhánh `main` sau khi gộp các Pull Request `#1`–`#5` (ngày `07/12/2026`)

---

## 1. Phương pháp và môi trường kiểm thử

Để đảm bảo chất lượng mã nguồn trong quá trình làm việc nhóm song song trên GitHub và theo dõi tiến độ minh bạch trên Trello, nhóm áp dụng kết hợp hai hình thức kiểm thử:

1. **Kiểm thử tự động mức đơn vị và tích hợp (`tests/test_tetris.cpp`):**
   - Bộ kiểm thử nhúng trực tiếp các hàm logic và quản lý trạng thái của `Tetris.cpp` thông qua kỹ thuật đổi tên điểm vào (`#define main tetris_main`), cho phép gọi và xác minh từng hàm (`fits`, `rotate`, `lockPiece`, `calcLineScore`, `addDropScore`, `calcLevel`, `getDropTicks`, `spawn`, `resetGame`, `loadHighScore`, `saveHighScore`, `updateHighScore`) bằng các khẳng định `assert` mà không cần can thiệp vào mã nguồn sản phẩm.
   - Đường dẫn tệp điểm cao `HIGHSCORE_FILE` được chuyển hướng sang tệp tạm `/tmp/terris_test_highscore.txt` và tự động dọn sạch khi kết thúc để quá trình chạy test hoàn toàn độc lập, lặp lại được và không sinh tệp phụ trong cây thư mục nguồn.
   - Trình biên dịch sử dụng cờ cảnh báo nghiêm ngặt `g++ -Wall -Wextra -std=c++17` trên môi trường POSIX (macOS / Linux terminal).

2. **Kiểm thử hộp đen theo danh mục yêu cầu và đối chiếu Trello (`tests/TEST_CASES.md`):**
   - Danh sách 14 ca kiểm thử (`TC-01` đến `TC-14`) được xây dựng bao phủ toàn bộ các chức năng **Bắt buộc** và **Nên có** đã cam kết tại Bảng 3.3 của Báo cáo Giai đoạn 1, đồng thời gắn mã thẻ Story tương ứng trên bảng Trello (`E3`, `E4`, `E5`, `E6`).
   - Mỗi ca kiểm thử ghi nhận rõ điều kiện đầu vào, kết quả mong đợi, kết quả thực tế và kết luận **Đạt / Không đạt** khớp với trạng thái thực tế của từng thẻ trên Trello.

---

## 2. Danh sách ca kiểm thử và kết quả thực thi

Bảng dưới đây tổng hợp toàn bộ 14 ca kiểm thử đã thiết lập và kết quả chạy kiểm chứng trên nhánh `main`:

| Mã ca | Thẻ Trello | Chức năng kiểm thử | Điều kiện / Thao tác | Kết quả mong đợi | Kết quả thực tế trên `main` | Kết quả |
|---|---|---|---|---|---|---|
| `TC-01` | `E3-S1`, `E3-S2` | Biên bảng 10×20 và va chạm khối (`fits`) | Đặt khối O tại biên trái (`x=-1`), biên phải (`x=9`), đáy (`y=19`) và đè lên ô đã có gạch (`board[5][5]=1`) | Trả về `false` ở mọi vị trí vượt biên/đè gạch; trả về `true` ở vùng trống hợp lệ | Khớp hoàn toàn qua kiểm thử tự động | **Đạt** |
| `TC-02` | `E3-S2` | Xoay khối 90° theo chiều kim đồng hồ (`rotate`) | Xoay khối T ở vùng trống; xoay khối I nằm ngang khi cột `x=2` bị vật cản chặn | Khối T xoay sang hướng mới; khối I giữ nguyên trạng thái cũ khi bị chặn | Khớp hoàn toàn qua kiểm thử tự động | **Đạt** |
| `TC-03` | `E3-S3` | Khóa khối, xóa 1 hàng và xóa 2 hàng không liên tiếp (`lockPiece`) | (a) Lấp đầy hàng `19`, đặt 1 ô lẻ ở hàng `18`; (b) Lấp đầy hàng `19` và `17`, đặt ô lẻ ở hàng `18` và `16` | Xóa đúng hàng đầy, bảo toàn và dồn chính xác các hàng lẻ phía trên xuống, cộng `100` và `300` điểm | Khớp hoàn toàn qua kiểm thử tự động | **Đạt** |
| `TC-04` | `E3-S3` | Xóa 4 hàng liên tiếp — Tetris (`lockPiece`) | Lấp đầy 4 hàng đáy (`16..19`) ở `level=1` rồi khóa khối | Xóa sạch 4 hàng, `totalLines=4`, cộng `800` điểm | Khớp hoàn toàn qua kiểm thử tự động | **Đạt** |
| `TC-05` | `E5-S1` | Quy đổi điểm xóa 1–4 hàng theo cấp độ (`calcLineScore`) | Truyền số hàng `-1, 0, 1, 2, 3, 4, 5` tại `level=2` | Trả về `0, 0, 200, 600, 1000, 1600, 1600` đúng bảng điểm Guideline đã thống nhất | Khớp hoàn toàn qua kiểm thử tự động | **Đạt** |
| `TC-06` | `E5-S1` | Cộng điểm rơi chậm và thả nhanh (`addDropScore`) | Thử `cells = 0`, `-2`; rơi chậm `3` ô (`+1/ô`); thả nhanh `5` ô (`+2/ô`) | Bỏ qua giá trị `<= 0`; tổng điểm tăng `3 + 10 = 13` | Khớp hoàn toàn qua kiểm thử tự động | **Đạt** |
| `TC-07` | `E5-S2` | Tăng cấp độ mỗi 10 hàng và tốc độ rơi (`calcLevel`, `getDropTicks`) | Kiểm tra tại `0, 9, 10, 25` hàng và tốc độ rơi ở `level = 1, 5, 9, 15` | `level` đạt `1, 1, 2, 3`; số nhịp rơi giảm từ `10` xuống `6`, `2` và giữ sàn an toàn `2` ở level cao | Khớp hoàn toàn qua kiểm thử tự động | **Đạt** |
| `TC-08` | `E5-S3` | Phát hiện điều kiện thua — Top out (`spawn`) | Lấp đầy 2 hàng đỉnh bảng (`y=0, 1`) rồi gọi `spawn()` | `spawn()` trả về `false`, bật cờ `gameOver = true` | Khớp hoàn toàn qua kiểm thử tự động | **Đạt** |
| `TC-09` | `E5-S3` | Chơi lại và đặt lại toàn bộ trạng thái (`resetGame`) | Giả lập ván thua (`score=999, level=4, totalLines=35, gameOver=true`), gọi `resetGame()` | Bảng 10×20 về `0`, `score=0, level=1, totalLines=0, gameOver=false`, sinh khối mới hợp lệ | Khớp hoàn toàn qua kiểm thử tự động | **Đạt** |
| `TC-10` | `E4-S3` | Ô Tiếp theo (`Next`) và ô Giữ (`Hold`) | Xem trước khối kế tiếp; nhấn phím `Hold` 2 lần trong cùng một lượt rơi | Hiển thị đúng khối sắp ra; chỉ cho phép đổi `Hold` tối đa 1 lần/lượt | Chưa có trên `main`; thẻ `[E4-S3]` (Duy phụ trách) đang ở trạng thái `Cần làm` trên Trello | **Không đạt** *(chờ tích hợp `E4-S3`)* |
| `TC-11` | `E5-S4` | Lưu/đọc điểm cao bền vững và chịu lỗi tệp (`highscore.txt`) | Lưu điểm `1250`, thử điểm thấp hơn `400`; đọc tệp không tồn tại, tệp rỗng, chuỗi lỗi `"500abc"`, số âm `"-250"`, số tràn `"999999999999"` | Giữ kỷ lục `1250`; các tệp thiếu/rỗng/hỏng/âm trả về `0` không văng ngoại lệ; số tràn kẹp ở `2147483647` | Khớp hoàn toàn qua kiểm thử tự động (sau khi gộp PR `#4`) | **Đạt** |
| `TC-12` | `E3-S4` | Bộ sinh khối túi 7 (`7-bag`) | Sinh liên tiếp 14 khối và thống kê phân bố 7 hình Tetromino | Mỗi túi 7 khối liên tiếp có đủ `I, O, T, S, Z, J, L` không trùng lặp | Hiện `spawn()` dùng `rand() % 7`; thẻ `[E3-S4]` (Bình phụ trách) đang ở `Cần làm` trên Trello | **Không đạt** *(chờ tích hợp `E3-S4`)* |
| `TC-13` | `E4-S1`, `E4-S2`, `E4-S4` | Nhận phím không chặn, giao diện màu ANSI, khối bóng (`Ghost`) & phím `Hard drop` | Điều khiển phím trực tiếp không cần `Enter`, thoát game khôi phục terminal; kiểm tra 7 màu, bóng khối và phím `Space` | Phím phản hồi tức thì, terminal về `stty sane`; hiển thị đủ 7 màu ANSI, khối bóng và thả nhanh | Đã đạt nhận phím không chặn (`a/d/w/s/r/q`), HUD và khôi phục `stty sane`; màu ANSI, Ghost và phím `Space` chờ `[E4-S2]`, `[E4-S4]` (`Cần làm`) | **Không đạt** *(mới đạt phần khung `E4-S1`)* |
| `TC-14` | `E6-S1`, `E6-S2`, `E6-S3` | Màn hình bắt đầu, hướng dẫn, tạm dừng và kết thúc | Mở menu bắt đầu/hướng dẫn, bấm phím tạm dừng khi đang chơi và kiểm tra màn hình kết thúc | Điều hướng được menu; tạm dừng giữ nguyên vị trí khối; màn hình kết thúc hiển thị đủ thông số và cho chơi lại | Đã hiển thị thông báo `Game Over` kèm `Score`, `High Score` và phím `R/Q`; menu bắt đầu và tạm dừng chờ Epic `E6` (`Cần làm`) | **Không đạt** *(chờ tích hợp `E6`)* |

### Thống kê tổng hợp kết quả kiểm thử (đối chiếu Trello ngày `07/12/2026`)

| Nhóm đánh giá | Số lượng ca | Tỷ lệ | Đối chiếu trạng thái Trello |
|---|---:|---:|---|
| **Đạt (`TC-01`–`TC-09`, `TC-11`)** | 10 | 71,4% | 100% các chức năng thuộc Epic `E5` (PR `#1`–`#4`), bộ khung logic lõi `Tetris.cpp` và bộ test `[E7-S1]` (PR `#5`) hoạt động đúng đặc tả, không còn lỗi mở. |
| **Không đạt do chờ tích hợp (`TC-10`, `TC-12`–`TC-14`)** | 4 | 28,6% | Khớp chính xác các thẻ đang ở cột `Cần làm` của Giai đoạn 2 trên Trello (`[E3-S4]`, `[E4-S2]`–`[E4-S4]`, `[E6-S1]`–`[E6-S3]`) trước mốc gộp `v1.0-rc` (`[E2-S4]`). |
| **Không đạt do lỗi hồi quy trên mã đã gộp** | 0 | 0,0% | Không phát sinh lỗi biên dịch hoặc sai lệch logic trên nhánh `main`. |

---

## 3. Các lỗi và xung đột tích hợp đã phát hiện, khắc phục

Trong quá trình phát triển song song nhiều nhánh tính năng và chạy kiểm thử tích hợp trên kho GitHub `26730114/Terris`, nhóm đã phát hiện và xử lý dứt điểm các lỗi/vấn đề kỹ thuật sau:

| Mã lỗi | Thời điểm / Nhánh phát hiện | Mô tả triệu chứng và nguyên nhân gốc | Biện pháp khắc phục và minh chứng Git | Trạng thái |
|---|---|---|---|---|
| `FIX-01` | Khi gộp song song PR `#2` (`[E5-S2]`), PR `#3` (`[E5-S3]`) và PR `#4` (`[E5-S4]`) vào `main` | **Xung đột vòng đời kết thúc ván và lưu điểm cao:** Nhánh `[E5-S4]` ban đầu thoát khỏi vòng lặp `while` khi thua để lưu và in `High Score` trước khi kết thúc chương trình, trong khi nhánh `[E5-S3]` giữ vòng lặp chạy ở trạng thái `gameOver = true` để chờ người chơi nhấn `R` (chơi lại) hoặc `Q` (thoát). Nếu gộp cơ học sẽ làm mất khả năng chơi lại hoặc bỏ sót việc ghi `highscore.txt` khi chơi nhiều ván liên tiếp. | Hợp nhất luồng trạng thái tại các commit gộp `92d9952`, `c7d2692` và `eb6101e`: gọi `updateHighScore()` ngay khi ghi điểm (`lockPiece`, `addDropScore`), khi đặt lại ván (`resetGame`) và khi nhấn `Q`, đồng thời hiển thị `High Score` trực tiếp trên HUD và dòng thông báo `Game Over`. | **Đã sửa** (Xác nhận qua `TC-09`, `TC-11`) |
| `FIX-02` | Kiểm thử biên cho `[E5-S4]` (`loadHighScore`) | **Nguy cơ văng ngoại lệ hoặc nhận điểm không hợp lệ từ tệp ngoài:** Nếu người dùng tự sửa tệp `highscore.txt` chứa chữ kèm số (ví dụ `"500abc"`), số âm (`"-250"`), tệp rỗng hoặc số vượt giới hạn kiểu `int` 32-bit, cách đọc số thông thường (`fin >> highScore` hoặc `stoi` không kiểm tra vị trí dừng) có thể gây lỗi hoặc làm sai lệch kỷ lục. | Cài đặt phân tích chuỗi an toàn bằng `stoll(token, &idx)` trong `loadHighScore()` (commit `2704628`): kiểm tra `idx == token.size()`, trả về `0` khi tệp thiếu/rỗng/âm/sai định dạng và kẹp trần tại `2147483647` (`INT_MAX`). | **Đã sửa** (Xác nhận qua `TC-11`) |
| `FIX-03` | Chạy kiểm thử tự động `[E7-S1]` sau khi cả PR `#4` và PR `#5` được gộp vào `main` | **Phát sinh tệp `highscore.txt` phụ trong thư mục nguồn và lệch thông tin thẻ Trello:** PR `#5` được tách nhánh trước khi PR `#4` gộp, nên khi chạy trên `main` mới, các ca `TC-03`, `TC-04`, `TC-06`, `TC-09` kích hoạt `updateHighScore()` tạo tệp `highscore.txt` ngay tại thư mục gốc repo; ngoài ra `TC-10` (Hold) từng ghi nhầm sang Epic `E6` thay vì `[E4-S3]`. | Chuyển hướng `HIGHSCORE_FILE` trong `tests/test_tetris.cpp` sang `/tmp/terris_test_highscore.txt` kèm lệnh dọn tệp tự động, bổ sung ca kiểm thử tự động cho hàng không liên tiếp (`TC-03`) và `TC-11`, đồng thời chuẩn hóa lại bảng ánh xạ Trello trong `tests/TEST_CASES.md`. | **Đã sửa** (PR `[E8-S3]`) |

---

## 4. Kế hoạch kiểm thử hồi quy cho bản `v1.0-rc`

Khi các thành viên hoàn tất và gộp các nhánh `E3` (Bình), `E4` (Duy) và `E6` (Vân Anh) vào bản tích hợp `v1.0-rc` (`[E2-S4]`, hạn `20/12/2026`), nhóm kiểm thử (Nhân chính, Duy phụ chạy chéo trên máy thứ hai theo Mục 1.1 Hợp đồng nhóm) sẽ thực hiện:

1. Mở rộng `tests/test_tetris.cpp` để tự động hóa `TC-10` (ràng buộc `Hold` 1 lần/lượt và đặt lại `Hold` trong `resetGame()`) cùng `TC-12` (kiểm chứng tính chất hoán vị đủ 7 khối của `7-bag`).
2. Chạy kiểm thử tương tác trên 2 kích thước terminal khác nhau cho `TC-13` và `TC-14`, ghi nhận phiếu lỗi (nếu có) lên Trello để xử lý trong `[E7-S2]`, `[E7-S3]`, `[E7-S4]` trước ngày đóng gói báo cáo cuối (`25/12`–`27/12/2026`).
