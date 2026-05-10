#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>
#include <QTimer> //定时器类。用来每隔一段时间执行某个操作。

#include "SharedMemoryManager.h"
#include "shm_common.h"

#include <QVector>//QVector：Qt 的动态数组，用来存历史数据（画曲线用）

QT_BEGIN_NAMESPACE
namespace Ui {
class Widget;
}
QT_END_NAMESPACE
//这是 Qt 自动生成的 UI 类的前向声明。widget.ui 文件会被编译成一个 Ui::Widget 类，这个声明告诉编译器"这个类存在，但定义在其他地方"。
class Widget : public QWidget
{
    Q_OBJECT // Qt 宏，表示这个类使用信号槽机制，必须写,不写的话，connect 会报错

public:
    explicit Widget(QWidget *parent = nullptr);
    //不能再写 Widget w = someParent;
    //必须写 Widget w(someParent);
    ~Widget() override;

private slots://Qt 的关键字，表示下面声明的是槽函数。
    void updateData();  // 定时读共享内存



protected:
    void paintEvent(QPaintEvent *event) override;
    //paintEvent：Qt 的绘图事件函数。当窗口需要重绘时，Qt 会自动调用这个函数
    //你不需要手动调用 paintEvent。当你调用 update() 时，Qt 会在合适的时机自动调用 paintEvent。

private:
    Ui::Widget *ui;//指向 UI 对象的指针，用来访问界面上拖拽的控件
    QTimer* m_timer;//定时器指针
    // int m_lastValue;
    QVector<int> m_dataPoints;//动态数组，存最近 100 个数据点，用来画曲线
    int m_currentValue;//最新读到的一个值，显示在右上角

    void readFromSharedMemory();//辅助函数，真正去共享内存读数据。

};


#endif // WIDGET_H
