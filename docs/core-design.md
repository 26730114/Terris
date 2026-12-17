# Thiết kế logic lõi [E8-S1]

Mục thiết kế logic lõi của báo cáo cuối. Bản LaTeX để ghép vào Overleaf: [`core-design.tex`](./core-design.tex).

Logic lõi nằm trong hai module: `src/board` giữ bảng và khối, `src/game` giữ điểm, level và trạng thái ván. Phần nhận phím, vẽ màn hình và âm thanh chỉ gọi các hàm của hai module này.

## Các module

| Module | Dữ liệu | Hàm chính |
|---|---|---|
| `src/board.h`, `src/board.cpp` | `board[H][W]`, `shapes[7][4][4]`, `colors[7]`, khối hiện tại `cur`, `curType`, `px`, `py`, túi 7 khối, `holdType`, `holdUsed` | `initBoard`, `getCell`, `fits`, `loadPiece`, `spawn`, `peekNext`, `resetBag`, `hold`, `rotate`, `dropDistance`, `clearRows` |
| `src/game.h`, `src/game.cpp` | `score`, `level`, `totalLines`, `highScore`, `gameOver` | `resetGame`, `lockPiece`, `stepDown`, `hardDrop`, `calcLineScore`, `addDropScore`, `calcLevel`, `getDropTicks`, `loadHighScore`, `saveHighScore`, `updateHighScore` |

## Vòng đời một khối

```mermaid
flowchart TD
    A[spawn: lấy khối từ túi 7] --> B{Còn chỗ ở đỉnh?}
    B -- Không --> Z[gameOver = true]
    B -- Có --> C[Khối rơi theo nhịp, người chơi di chuyển, xoay, giữ]
    C --> D{Rơi tiếp được?}
    D -- Có --> C
    D -- Không, hoặc thả nhanh --> E[lockPiece: ghi khối vào bảng]
    E --> F[clearRows: xóa hàng đầy]
    F --> G[Cộng điểm, cộng số hàng, tính lại level]
    G --> A
```

## Bảng chơi

- Bảng là mảng `int board[H][W]` với `W = 10`, `H = 20`.
- Ô trống có giá trị `0`.
- Ô đã khóa lưu `loại khối + 1` (từ `1` đến `7`), để phần vẽ biết tô màu nào.
- `initBoard()` đặt mọi ô về `0`.
- `getCell(x, y)` trả giá trị ô, hoặc `-1` nếu `(x, y)` nằm ngoài bảng.

## Bảy khối và màu

- Mỗi khối là một ma trận `4×4` trong `shapes[7][4][4]`, theo thứ tự I, O, T, S, Z, J, L.
- Ô có giá trị `1` là phần thân khối.
- `colors[7]` giữ mã màu 256 màu của terminal cho từng khối: `51, 220, 135, 46, 196, 33, 208`.
- Khối đang rơi là `cur[4][4]`, loại khối là `curType`, góc trên trái của ma trận nằm ở `(px, py)`.
- `loadPiece(type)` chép hình khối vào `cur` và đặt khối ở `px = 3`, `py = 0`.

## Mô hình Block đa hình

- `Block(type)` chép shape tương ứng vào ma trận riêng 4×4; `Block::rotate()` xoay theo chiều kim đồng hồ trong khung vuông 3×3.
- `IBlock` dùng khung 4×4; `OBlock::rotate()` không đổi hình.
- `makeBlock(type)` tạo `IBlock` cho type 0, `OBlock` cho type 1, và `Block` cho các type còn lại trong miền 0–6.
- `board.cpp` giữ khối đang rơi trong `std::unique_ptr<Block>`: `loadPiece` tạo khối bằng `makeBlock(type)`, `rotate()` gọi `Block::rotate()` rồi chép hình sang `cur` bằng `copyTo` (E4-S5).

## Va chạm

- `fits(s, x, y)` kiểm tra ma trận `s` đặt tại `(x, y)` có hợp lệ không.
- Với mỗi ô thân khối, hàm gọi `getCell`; ô ngoài bảng (`-1`) hoặc ô đã có gạch (khác `0`) đều làm hàm trả `false`.
- Mọi thao tác di chuyển, xoay, rơi đều thử bằng `fits` trước khi đổi vị trí.

## Xoay và dịch tường

- `rotate()` xoay khối 90° theo chiều kim đồng hồ trong khung riêng của khối.
- Cỡ khung `n` là chỉ số hàng hoặc cột lớn nhất có ô thân khối, cộng 1: `2` cho O, `3` cho T, S, Z, J, L, `4` cho I.
- Công thức xoay trong khung `n×n`: ô `(i, j)` chuyển sang `(j, n - 1 - i)`.
- Nhờ khung riêng, khối O xoay xong vẫn đứng yên tại chỗ.
- Sau khi xoay, hàm thử lần lượt độ dịch ngang `0, -1, +1, -2, +2` (dịch tường đơn giản).
- Nếu cả năm vị trí đều vướng, hàm nhấc khối lên 1 hàng (khối I tối đa 2 hàng) rồi thử lại. Nhờ vậy khối nằm phẳng trên đáy vẫn xoay được.
- Vị trí đầu tiên vừa thì được nhận; không vị trí nào vừa thì khối giữ nguyên hình cũ.

## Khoảng thả, rơi và thả nhanh

- `dropDistance()` đếm số hàng khối còn rơi được trước khi chạm đáy hoặc chạm gạch.
- Khối bóng (ghost) được vẽ tại hàng `py + dropDistance()`.
- `stepDown()` là một nhịp rơi: nếu rơi được thì tăng `py` và trả `-1`; nếu không thì khóa khối, sinh khối mới và trả số hàng vừa xóa.
- `hardDrop()` đưa khối xuống `dropDistance()` hàng, cộng `+2` điểm mỗi hàng, khóa khối, sinh khối mới và trả số hàng vừa xóa.
- Khi người chơi bấm rơi chậm, mỗi hàng được cộng +1 điểm `addDropScore(1, false)`.

## Khóa khối, xóa hàng, điểm và level

- `lockPiece()` ghi khối vào bảng (`curType + 1`), rồi gọi `clearRows()`.
- `clearRows()` quét từ dưới lên; hàng đầy bị xóa, các hàng trên dồn xuống một hàng, hàng trên cùng được làm trống. Hàm trả số hàng đã xóa, kể cả khi các hàng không liền nhau.
- Khi có hàng bị xóa, `lockPiece()` cộng `calcLineScore(số hàng, level)` vào `score`.
- `calcLineScore` dùng bảng `0, 100, 300, 500, 800` cho 0 đến 4 hàng, nhân với level; quá 4 hàng tính như 4.
- `totalLines` cộng thêm số hàng vừa xóa; `level = calcLevel(totalLines) = 1 + totalLines`.
- Tốc độ rơi: `getDropTicks(level) = 11 - level`, tối thiểu `2`; mỗi nhịp dài 50 ms, nên level 1 rơi mỗi 500 ms và nhanh nhất là 100 ms.
- Điểm cao được ghi vào `highscore.txt` mỗi khi `score` vượt `highScore` (`updateHighScore`).

## Bộ sinh khối túi 7

- Túi `bag[7]` chứa đủ 7 loại khối, được xáo trộn bằng thuật toán Fisher–Yates.
- Mỗi lần lấy khối, hàm lấy phần tử tiếp theo trong túi; hết túi thì xáo túi mới.
- Vì vậy mỗi nhóm 7 khối liên tiếp có đủ 7 loại, không loại nào lặp.
- `peekNext()` trả loại khối sẽ ra ở lần `spawn()` kế tiếp; ô Next dùng hàm này.
- `resetBag()` làm rỗng túi; `resetGame()` gọi nó để ván mới bắt đầu túi mới.

## Giữ khối (Hold)

- `holdType` là loại khối đang giữ (`-1` khi chưa giữ); `holdUsed` cho biết khối hiện tại đã dùng Hold chưa.
- Lần giữ đầu tiên: khối hiện tại vào ô Hold, khối tiếp theo được sinh ra.
- Các lần sau: khối hiện tại và khối đang giữ đổi chỗ cho nhau; khối lấy ra bắt đầu lại ở đỉnh bảng.
- Mỗi khối chỉ được giữ một lần; `spawn()` đặt lại `holdUsed = false` khi khối mới xuất hiện.
- Nếu khối lấy ra không còn chỗ ở đỉnh, `hold()` trả `false` và ván kết thúc.

## Sinh khối và kết thúc ván

- `spawn()` lấy loại khối từ `peekNext()`, rút khối kế tiếp từ túi, gọi `loadPiece` và trả `fits(cur, px, py)`.
- Khi `spawn()` trả `false`, khối mới không còn chỗ ở đỉnh: `gameOver` được đặt là `true`.
- `resetGame()` lưu điểm cao, làm trống bảng, làm rỗng túi, xóa ô Hold, đặt `score = 0`, `level = 1`, `totalLines = 0`, rồi sinh khối đầu tiên.

## Kiểm thử liên quan

Các hàm trên được kiểm thử tự động trong `tests/test_tetris.cpp` (chạy bằng `make test`). Danh sách ca kiểm thử nằm ở `tests/TEST_CASES.md`.
