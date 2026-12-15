# Tổng quan và quy trình làm việc [E8-S5]

Mục tổng quan và quy trình làm việc của báo cáo cuối. Bản LaTeX để ghép vào Overleaf: [`overview-workflow.tex`](./overview-workflow.tex).

## Tổng quan sản phẩm

Terris là game xếp khối rơi chạy trong terminal, viết bằng C++. Người chơi điều khiển khối đang rơi để lấp đầy hàng ngang; hàng đầy bị xóa và được cộng điểm.

Bản hiện tại có các chức năng sau:

- Bảng 10×20, bảy khối I, O, T, S, Z, J, L, mỗi khối một màu.
- Di chuyển trái/phải, xoay có dịch tường, rơi chậm (+1 điểm mỗi hàng), thả nhanh (+2 điểm mỗi hàng).
- Khối bóng (ghost) chỉ vị trí khối sẽ dừng.
- Ô NEXT xem trước khối kế tiếp; ô HOLD giữ khối, mỗi khối giữ được một lần.
- Bộ sinh khối túi 7: mỗi 7 khối có đủ 7 loại.
- Điểm theo số hàng xóa (100/300/500/800 nhân level), level tăng sau mỗi hàng xóa, khối rơi nhanh dần.
- Điểm cao lưu vào tệp `highscore.txt`.
- Màn hình bắt đầu (Chơi, Hướng dẫn, Thoát), trang hướng dẫn phím, màn hình tạm dừng (Tiếp tục, Chơi lại, Thoát), màn hình kết thúc (Chơi lại, Thoát).
- Nhạc nền và hiệu ứng âm thanh khi di chuyển, xoay, thả, xóa hàng, lên level, thua; phím `m` bật/tắt.
- Báo "Terminal too small" khi cửa sổ nhỏ hơn 44×23 ký tự.

## Công nghệ

| Phần | Cách làm |
|---|---|
| Ngôn ngữ, build | C++17, `make` (Makefile tách đối tượng theo module) |
| Nhận phím | `termios`: tắt chế độ chờ Enter và tắt hiện phím, đọc không chặn; khôi phục terminal khi thoát |
| Hiển thị | Mã thoát ANSI 256 màu; vẽ đè từ góc trên màn hình thay vì xóa màn hình, nên không nhấp nháy |
| Âm thanh | Lúc khởi động, game tự tạo các tệp WAV (nhạc và hiệu ứng) rồi phát nền bằng `afplay` (macOS) hoặc `paplay`/`aplay` (Linux); không có trình phát thì game chạy im lặng |
| Kiểm thử | `tests/test_tetris.cpp` chạy bằng `make test`; danh sách ca kiểm thử ở `tests/TEST_CASES.md` |

## Quy trình làm việc

```mermaid
flowchart LR
    A[Thẻ Trello: Cần làm] --> B[Tạo nhánh theo story]
    B --> C[Commit theo quy ước]
    C --> D[Mở pull request theo template]
    D --> E[Thẻ: Chờ duyệt]
    E --> F[Gộp vào main]
    F --> G[Thẻ: Hoàn tất]
```

- **Kho mã:** GitHub `26730114/Terris`, nhánh chính `main`.
- **Nhánh:** mỗi story một nhánh, đặt tên `<type>/<story>-<short-name>`, ví dụ `feat/e5-s1-scoring`, `refactor/e2-s2-modules`.
- **Commit:** theo dạng `<type>(<scope>): <summary> [<story>]`, ví dụ `feat(score): implement line-clear and drop scoring [E5-S1]`. Các loại dùng: `feat`, `fix`, `docs`, `test`, `refactor`, `chore`.
- **Pull request:** mẫu `.github/pull_request_template.md` yêu cầu ghi thẻ Trello, nội dung thay đổi, cách kiểm thử và danh sách tự kiểm.
- **Trello:** bảng `Tetris` có các cột Epic, Cần làm, Đang thực hiện, Chờ duyệt, Hoàn tất. Mỗi story có người chính, người phụ (duyệt, thay thế khi vắng), người kiểm tra, hạn và danh sách subtask.
- **Mốc phát hành:** tag `v0.1` là bản chơi được đầu tiên (khối rơi, di chuyển, xoay, xóa hàng); tag `v1.0-rc` là bản đầy đủ để bắt đầu kiểm thử.

Hai điểm lệch so với kế hoạch ban đầu:

- Nhánh `main` không bật bảo vệ (bắt buộc pull request và người duyệt). Đây là quyết định của nhóm; quy ước "không push thẳng lên main" chỉ ghi trong README.
- Trong 27 pull request đã gộp, chỉ #20 và #21 có lượt review được ghi trên GitHub.

## Đóng góp

Số liệu lấy từ `git log` và danh sách pull request trên GitHub, tính đến ngày 14/12/2026. Commit thường không tính commit gộp (merge).

| Thành viên (tài khoản Git) | Commit thường | Pull request đã mở và được gộp | Pull request tự tay gộp |
|---|---|---|---|
| Trần Minh Mẫn (`26730114`) | 33 | 8 (#6, #9, #10, #11, #13, #14, #15, #21) | 7 |
| Nguyễn Quang Nhân (`nhannqgh`) | 11 | 11 (#1–#5, #7, #8, #12, #16, #22, #29) | 12 |
| Võ Thị Bé Bình (`26730089-vothibebinh`) | 16 | 3 (#17, #18, #24) | 0 |
| Đoàn Bảo Duy (`duydoan141199`) | 14 | 3 (#19, #20, #23) | 5 |
| Trần Phạm Vân Anh (`26730087`) | 7 | 2 (#26, #28) | 3 |

Cả năm thành viên đều có commit trên `main`. Hai pull request #25 và #27 được đóng mà không gộp. Bảng chỉ đếm commit và pull request, không phản ánh phần việc ngoài kho mã như báo cáo trên Overleaf hay quản lý Trello.
