#include "numbersmodel.h"

#include <QSettings>

NumbersModel::NumbersModel(QObject *parent)
    : QObject(parent), m_a(10), m_b(50), m_c(90)
{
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
    if (a > m_c) a = m_c;
    int b = m_b;
    if (b < a) b = a;
    apply(a, b, m_c);
}

void NumbersModel::setC(int value)
{
    int c = clampToRange(value);
    if (c < m_a) c = m_a;
    int b = m_b;
    if (b > c) b = c;
    apply(m_a, b, c);
}

void NumbersModel::setB(int value)
{
    int b = value;
    if (b < m_a) b = m_a;
    if (b > m_c) b = m_c;
    apply(m_a, b, m_c);
}

void NumbersModel::apply(int a, int b, int c)
{
    if (a == m_a && b == m_b && c == m_c)
        return;

    m_a = a;
    m_b = b;
    m_c = c;
    emit changed();
}

int NumbersModel::clampToRange(int value) const
{
    if (value < MIN_VALUE) return MIN_VALUE;
    if (value > MAX_VALUE) return MAX_VALUE;
    return value;
}

void NumbersModel::load() {
    QSettings settings;
    int a = clampToRange(settings.value("A", m_a).toInt());
    int b = clampToRange(settings.value("B", m_b).toInt());
    int c = clampToRange(settings.value("C", m_c).toInt());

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