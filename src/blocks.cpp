#include "blocks.h"
#include "board.h"

Block::Block(int type) : kind(type), shape{} {
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            shape[i][j] = shapes[type][i][j];
}

int Block::type() const { return kind; }

int Block::cell(int i, int j) const {
    return i >= 0 && i < 4 && j >= 0 && j < 4 ? shape[i][j] : 0;
}

void Block::copyTo(int out[4][4]) const {
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            out[i][j] = shape[i][j];
}

int Block::size() const { return 3; }

void Block::rotate() {
    // TODO(Bình, E3-S5): xoay 90 độ theo chiều kim đồng hồ trong khung size() x size(), ô (i, j) chuyển tới (j, n - 1 - i)
}

OBlock::OBlock() : Block(1) {}

void OBlock::rotate() {
    // TODO(Bình, E3-S5): khối O xoay không đổi hình, quyết định giữ trống hay không và giải thích trong PR
}

IBlock::IBlock() : Block(0) {}

int IBlock::size() const {
    // TODO(Bình, E3-S5): khối I xoay trong khung 4 x 4
    return Block::size();
}

Block* makeBlock(int type) {
    // TODO(Bình, E3-S5): type 0 trả IBlock, type 1 trả OBlock, còn lại trả Block
    return new Block(type);
}
