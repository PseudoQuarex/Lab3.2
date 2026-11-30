#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>

class QLineEdit;
class QSpinBox;
class QSlider;
class QGridLayout;
class NumbersModel;

class Widget : public QWidget
{
    Q_OBJECT

public:
    explicit Widget(NumbersModel &model, QWidget *parent = nullptr);

private slots:
    void onModelChanged();

private:
    struct Row {
        QLineEdit *edit;
        QSpinBox *spin;
        QSlider *slider;
    };

    void createColumn(QGridLayout *layout, int index, const QString &title);
    void onLineEditFinished(int index);
    void applyEdit(int index, int value);
    int modelValue(int index) const;
    void showValues();

    NumbersModel &m_model;
    Row m_rows[3];
    int m_updateCount;
    bool m_signalReceived;
};

#endif // WIDGET_H