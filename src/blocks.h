#pragma once

class Block {
public:
    explicit Block(int type);
    virtual ~Block() = default;
    int type() const;
    int cell(int i, int j) const;
    void copyTo(int out[4][4]) const;
    virtual void rotate();

protected:
    int kind;
    int shape[4][4];
    virtual int size() const;
};

class OBlock : public Block {
public:
    OBlock();
    void rotate() override;
};

class IBlock : public Block {
public:
    IBlock();

protected:
    int size() const override;
};

Block* makeBlock(int type);
