/****************************************************************************
** Meta object code from reading C++ file 'mainwindow.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.15.13)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../../mainwindow.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'mainwindow.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.15.13. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_MainWindow_t {
    QByteArrayData data[25];
    char stringdata0[387];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_MainWindow_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_MainWindow_t qt_meta_stringdata_MainWindow = {
    {
QT_MOC_LITERAL(0, 0, 10), // "MainWindow"
QT_MOC_LITERAL(1, 11, 22), // "on_startButton_clicked"
QT_MOC_LITERAL(2, 34, 0), // ""
QT_MOC_LITERAL(3, 35, 21), // "on_stopButton_clicked"
QT_MOC_LITERAL(4, 57, 22), // "on_pauseButton_clicked"
QT_MOC_LITERAL(5, 80, 27), // "on_addProductButton_clicked"
QT_MOC_LITERAL(6, 108, 26), // "on_saveStateButton_clicked"
QT_MOC_LITERAL(7, 135, 26), // "on_loadStateButton_clicked"
QT_MOC_LITERAL(8, 162, 19), // "updateStationStatus"
QT_MOC_LITERAL(9, 182, 9), // "stationId"
QT_MOC_LITERAL(10, 192, 6), // "status"
QT_MOC_LITERAL(11, 199, 8), // "progress"
QT_MOC_LITERAL(12, 208, 17), // "updateBufferCount"
QT_MOC_LITERAL(13, 226, 8), // "bufferId"
QT_MOC_LITERAL(14, 235, 8), // "newCount"
QT_MOC_LITERAL(15, 244, 16), // "appendLogMessage"
QT_MOC_LITERAL(16, 261, 7), // "message"
QT_MOC_LITERAL(17, 269, 18), // "onProductProcessed"
QT_MOC_LITERAL(18, 288, 14), // "onStatsUpdated"
QT_MOC_LITERAL(19, 303, 11), // "SystemStats"
QT_MOC_LITERAL(20, 315, 5), // "stats"
QT_MOC_LITERAL(21, 321, 21), // "onThreadStatusChanged"
QT_MOC_LITERAL(22, 343, 10), // "threadName"
QT_MOC_LITERAL(23, 354, 15), // "produceProducts"
QT_MOC_LITERAL(24, 370, 16) // "updateThreadList"

    },
    "MainWindow\0on_startButton_clicked\0\0"
    "on_stopButton_clicked\0on_pauseButton_clicked\0"
    "on_addProductButton_clicked\0"
    "on_saveStateButton_clicked\0"
    "on_loadStateButton_clicked\0"
    "updateStationStatus\0stationId\0status\0"
    "progress\0updateBufferCount\0bufferId\0"
    "newCount\0appendLogMessage\0message\0"
    "onProductProcessed\0onStatsUpdated\0"
    "SystemStats\0stats\0onThreadStatusChanged\0"
    "threadName\0produceProducts\0updateThreadList"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_MainWindow[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
      14,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

 // slots: name, argc, parameters, tag, flags
       1,    0,   84,    2, 0x08 /* Private */,
       3,    0,   85,    2, 0x08 /* Private */,
       4,    0,   86,    2, 0x08 /* Private */,
       5,    0,   87,    2, 0x08 /* Private */,
       6,    0,   88,    2, 0x08 /* Private */,
       7,    0,   89,    2, 0x08 /* Private */,
       8,    3,   90,    2, 0x08 /* Private */,
      12,    2,   97,    2, 0x08 /* Private */,
      15,    1,  102,    2, 0x08 /* Private */,
      17,    1,  105,    2, 0x08 /* Private */,
      18,    1,  108,    2, 0x08 /* Private */,
      21,    2,  111,    2, 0x08 /* Private */,
      23,    0,  116,    2, 0x08 /* Private */,
      24,    0,  117,    2, 0x08 /* Private */,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Int, QMetaType::QString, QMetaType::Int,    9,   10,   11,
    QMetaType::Void, QMetaType::Int, QMetaType::Int,   13,   14,
    QMetaType::Void, QMetaType::QString,   16,
    QMetaType::Void, QMetaType::Int,    9,
    QMetaType::Void, 0x80000000 | 19,   20,
    QMetaType::Void, QMetaType::QString, QMetaType::QString,   22,   10,
    QMetaType::Void,
    QMetaType::Void,

       0        // eod
};

void MainWindow::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<MainWindow *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->on_startButton_clicked(); break;
        case 1: _t->on_stopButton_clicked(); break;
        case 2: _t->on_pauseButton_clicked(); break;
        case 3: _t->on_addProductButton_clicked(); break;
        case 4: _t->on_saveStateButton_clicked(); break;
        case 5: _t->on_loadStateButton_clicked(); break;
        case 6: _t->updateStationStatus((*reinterpret_cast< int(*)>(_a[1])),(*reinterpret_cast< const QString(*)>(_a[2])),(*reinterpret_cast< int(*)>(_a[3]))); break;
        case 7: _t->updateBufferCount((*reinterpret_cast< int(*)>(_a[1])),(*reinterpret_cast< int(*)>(_a[2]))); break;
        case 8: _t->appendLogMessage((*reinterpret_cast< const QString(*)>(_a[1]))); break;
        case 9: _t->onProductProcessed((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 10: _t->onStatsUpdated((*reinterpret_cast< const SystemStats(*)>(_a[1]))); break;
        case 11: _t->onThreadStatusChanged((*reinterpret_cast< const QString(*)>(_a[1])),(*reinterpret_cast< const QString(*)>(_a[2]))); break;
        case 12: _t->produceProducts(); break;
        case 13: _t->updateThreadList(); break;
        default: ;
        }
    }
}

QT_INIT_METAOBJECT const QMetaObject MainWindow::staticMetaObject = { {
    QMetaObject::SuperData::link<QMainWindow::staticMetaObject>(),
    qt_meta_stringdata_MainWindow.data,
    qt_meta_data_MainWindow,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *MainWindow::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *MainWindow::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_MainWindow.stringdata0))
        return static_cast<void*>(this);
    return QMainWindow::qt_metacast(_clname);
}

int MainWindow::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QMainWindow::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 14)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 14;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 14)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 14;
    }
    return _id;
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
