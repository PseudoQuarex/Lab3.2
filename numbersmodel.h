#ifndef NUMBERSMODEL_H
#define NUMBERSMODEL_H

#include <QObject>

// Модель: три целых числа A, B, C, всегда выполняется A <= B <= C.
// Модель самодостаточна: сама хранит пределы значений, сама проверяет и
// пересчитывает числа, сама сохраняет и восстанавливает их между запусками.
// Модель работает только с числами (не со строками) и ничего не знает о форме.
class NumbersModel : public QObject
{
    Q_OBJECT

public:
    explicit NumbersModel(QObject *parent = nullptr);
    ~NumbersModel() override;   // здесь значения сохраняются

    // пределы значений задаются только здесь
    int minValue() const;
    int maxValue() const;

    int a() const;
    int b() const;
    int c() const;

    // A: значение не может превышать C (A ограничивается значением C),
    // при A > B число B "подтягивается" за A
    void setA(int value);

    // C: значение не может быть меньше A (C ограничивается значением A),
    // при C < B число B "подтягивается" за C
    void setC(int value);

    // B: ограничивающее поведение (значение приводится к ближайшему допустимому,
    // то есть в пределы [A, C])
    void setB(int value);

signals:
    // испускается самой моделью, ровно один раз на любое изменение,
    // и только если хотя бы одно число действительно изменилось
    void changed();

private:
    void apply(int a, int b, int c);   // атомарное применение трёх значений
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