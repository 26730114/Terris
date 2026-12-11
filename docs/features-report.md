# Chức năng chính và chức năng dự kiến [E1-S5]

Mục 3.4 và 3.5 của báo cáo giai đoạn 1. Bản LaTeX để ghép vào Overleaf: [`features-report.tex`](./features-report.tex).

## 3.4. Các chức năng chính

Các phiên bản Tetris theo Guideline thường có những chức năng sau:

- **Xem khối tiếp theo (Next):** hiển thị một hoặc nhiều khối sắp rơi, một số bản cho xem tới sáu khối [1].
- **Giữ khối (Hold):** cất khối hiện tại để dùng sau hoặc đổi lấy khối đang giữ; sau mỗi lần dùng phải chờ khối khóa xuống mới được dùng tiếp [1].
- **Bóng khối (Ghost piece):** hiển thị trước vị trí khối sẽ dừng lại [1].
- **Rơi chậm và thả nhanh:** rơi chậm (soft drop) đưa khối xuống nhanh hơn nhưng chưa khóa; thả nhanh (hard drop) đưa khối xuống đáy và khóa ngay [1]. Cả hai đều được cộng điểm theo số ô rơi [2].
- **Điểm, level và số hàng:** xóa càng nhiều hàng cùng lúc thì điểm càng cao, nhân theo level [2]. Nhiều bản tăng một level sau mỗi 10 hàng; level càng cao, khối rơi càng nhanh [3].
- **Chế độ chơi:** Marathon (chơi đến một level định sẵn, thường là 15, hoặc chơi không giới hạn) [3]; Sprint (xóa 40 hàng nhanh nhất) [4]; Ultra (ghi nhiều điểm nhất trong thời gian giới hạn, thường 2 hoặc 3 phút) [5].

Ngoài các chức năng trên, nhóm xem tạm dừng, chơi lại và lưu điểm cao là những tiện ích cần có để người chơi chủ động trong ván và có mục tiêu phá kỷ lục.

## 3.5. Chức năng dự kiến cho game của nhóm

Từ khảo sát trên, nhóm dự kiến phát triển game Tetris chạy trong terminal. Code khởi tạo đã có bảng 10×20, bảy khối, di chuyển trái/phải, xoay, rơi chậm, xóa hàng, cộng cố định 100 điểm mỗi hàng và kết thúc ván khi khối mới không còn chỗ. Bảng dưới đây liệt kê phần nhóm sẽ phát triển thêm theo ba mức ưu tiên, kèm thẻ Trello để theo dõi.

| Mức | Chức năng | Kết quả người chơi thấy | Thẻ Trello |
|---|---|---|---|
| Bắt buộc | Xem khối tiếp theo | Khung bên hiện khối sẽ rơi kế tiếp. | E4-S3 |
| Bắt buộc | Thả nhanh | Một phím đưa khối xuống đáy và khóa ngay. | E4-S4 |
| Bắt buộc | Tính điểm theo số hàng | 100/300/500/800 điểm cho 1/2/3/4 hàng, nhân theo level; cộng điểm rơi chậm và thả nhanh. | E5-S1 |
| Bắt buộc | Level tăng tốc độ | Lên một level sau mỗi hàng xóa, khối rơi nhanh hơn. | E5-S2 |
| Bắt buộc | Tạm dừng và chơi lại | Dừng rồi tiếp tục đúng trạng thái; ván mới không còn dữ liệu ván cũ. | E5-S3, E6-S2, E6-S3 |
| Nên có | Bóng khối | Thấy trước vị trí khối sẽ dừng. | E4-S4 |
| Nên có | Giữ khối | Cất hoặc đổi khối, tối đa một lần mỗi lượt rơi. | E4-S3 |
| Nên có | Túi 7 khối | Mỗi túi phát đủ bảy khối, không phải chờ một khối quá lâu. | E3-S4 |
| Nên có | Lưu điểm cao vào tệp | Điểm cao vẫn còn sau khi tắt game. | E5-S4 |
| Nên có | Màu cho từng khối | Bảy khối có màu phân biệt trong terminal. | E3-S1, E4-S2 |
| Mở rộng | Menu bắt đầu và hướng dẫn trong game | Xem cách chơi và phím điều khiển trước khi vào ván. | E6-S1 |
| Mở rộng | Chế độ Sprint 40 hàng | Đo thời gian xóa đủ 40 hàng. | Chưa lập thẻ |
| Mở rộng | Âm thanh | Có tiếng báo khi xóa hàng và khi thua. | Chưa lập thẻ |

Nhóm hoàn thành mức *Bắt buộc* trước để có một ván chơi trọn vẹn, sau đó đến mức *Nên có*. Các chức năng *Mở rộng* chỉ làm khi còn thời gian và không ảnh hưởng đến kiểm thử.

## Tài liệu tham khảo

- [1] TetrisWiki, “Tetris Guideline”. https://tetris.wiki/Tetris_Guideline, truy cập ngày 03/12/2026.
- [2] TetrisWiki, “Scoring”. https://tetris.wiki/Scoring, truy cập ngày 03/12/2026.
- [3] TetrisWiki, “Marathon”. https://tetris.wiki/Marathon, truy cập ngày 08/12/2026.
- [4] TetrisWiki, “40 lines”. https://tetris.wiki/Sprint, truy cập ngày 08/12/2026.
- [5] TetrisWiki, “Ultra”. https://tetris.wiki/Ultra, truy cập ngày 08/12/2026.
