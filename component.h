#ifndef COMPONENT_H
#define COMPONENT_H

#include <QString>

class Component
{
public:
    Component(int id = 0, const QString &name = "Component");
    virtual ~Component() {}

    int getId() const { return m_id; }
    QString getName() const { return m_name; }
    void setName(const QString &name) { m_name = name; }

protected:
    int m_id;
    QString m_name;
};

#endif // COMPONENT_H
