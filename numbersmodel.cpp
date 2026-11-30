#include "numbersmodel.h"

#include <QSettings>

NumbersModel::NumbersModel(QObject *parent)
    : QObject(parent), m_a(10), m_b(50), m_c(90)
{
    // восстанавливаем значения без уведомлений: подписчиков ещё нет,
    // форма при создании один раз сама прочитает значения
    load();
}

NumbersModel::~NumbersModel()
{
    save();
}

int NumbersModel::minValue() const { return MIN_VALUE; }
int NumbersModel::maxValue() const { return MAX_VALUE; }
int NumbersModel::a() const { return m_a; }
int NumbersModel::b() const { return m_b; }
int NumbersModel::c() const { return m_c; }

void NumbersModel::setA(int value)
{
    int a = clampToRange(value);
    // A не может быть больше C: максимум, который может принять A, это C
    if (a > m_c) a = m_c;
    int b = m_b;
    // если A стало больше B, B "подтягивается" за A
    if (b < a) b = a;
    apply(a, b, m_c);
}

void NumbersModel::setC(int value)
{
    int c = clampToRange(value);
    // C не может быть меньше A: минимум, который может принять C, это A
    if (c < m_a) c = m_a;
    int b = m_b;
    // если C стало меньше B, B "подтягивается" за C
    if (b > c) b = c;
    apply(m_a, b, c);
}

void NumbersModel::setB(int value)
{
    // ближайшее допустимое к введённому значение лежит в пределах [A, C]
    int b = value;
    if (b < m_a) b = m_a;
    if (b > m_c) b = m_c;
    apply(m_a, b, m_c);
}

void NumbersModel::apply(int a, int b, int c)
{
    // ничего не изменилось - никого не уведомляем
    if (a == m_a && b == m_b && c == m_c)
        return;

    // все три значения меняются разом, и только потом сообщаем об этом:
    // наружу никогда не видно "промежуточного" состояния
    m_a = a;
    m_b = b;
    m_c = c;
    emit changed();   // одно уведомление на любое изменение
}

int NumbersModel::clampToRange(int value) const
{
    if (value < MIN_VALUE) return MIN_VALUE;
    if (value > MAX_VALUE) return MAX_VALUE;
    return value;
}

void NumbersModel::load()
{
    QSettings settings;
    int a = clampToRange(settings.value("A", m_a).toInt());
    int b = clampToRange(settings.value("B", m_b).toInt());
    int c = clampToRange(settings.value("C", m_c).toInt());

    // защита от испорченного файла настроек: восстанавливаем порядок A <= B <= C
    if (c < a) c = a;
    if (b < a) b = a;
    if (b > c) b = c;

    m_a = a;
    m_b = b;
    m_c = c;
}

void NumbersModel::save() const
{
    QSettings settings;
    settings.setValue("A", m_a);
    settings.setValue("B", m_b);
    settings.setValue("C", m_c);
}