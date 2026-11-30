#ifndef NUMBERSMODEL_H
#define NUMBERSMODEL_H

#include <QObject>

class NumbersModel : public QObject
{
    Q_OBJECT

public:
    explicit NumbersModel(QObject *parent = nullptr);
    ~NumbersModel() override;

    int minValue() const;
    int maxValue() const;

    int a() const;
    int b() const;
    int c() const;

    void setA(int value);

    void setC(int value);

    void setB(int value);

signals:
    void changed();

private:
    void apply(int a, int b, int c);
    int clampToRange(int value) const;
    void load();
    void save() const;

    static constexpr int MIN_VALUE = 0;
    static constexpr int MAX_VALUE = 100;

    int m_a;
    int m_b;
    int m_c;
};

#endif // NUMBERSMODEL_H