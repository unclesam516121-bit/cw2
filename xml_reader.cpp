#include "xml_reader.h"
#include <qcoreapplication.h>
#include <QDomDocument>
#include <QFile>
#include <QAbstractItemModel>

struct Node
{
    Node* parent;
    QList <Node*> children;
    QString text;
    int x, y;
    Node(Node* p = nullptr) : parent(p), x(0), y(0)
    {};
};

class Parser : QAbstractItemModel
{
    Q_OBJECT
    Q_INVOKABLE Node* parse(QDomElement xml_elem, Node* parent_node)
    {
        Node* current_node = new Node(parent_node);
        current_node->text = xml_elem.tagName();
        QDomElement child_xml = xml_elem.firstChildElement();
        while(!child_xml.isNull())
        {
            Node* next_node = parse(child_xml, current_node);
            current_node->children.append(next_node);
            child_xml = child_xml.nextSiblingElement();
        }
        return current_node;
    }
public:
    Q_INVOKABLE QModelIndex index(int row, int column, const QModelIndex &parent = QModelIndex(), Node* root_Node = nullptr) const
    {
        if(!hasIndex(row, column, parent))
        {
            return QModelIndex();
        }
        Node* node;
        if (!parent.isValid())
        {
            node = root_Node;
        }
        else
        {
            node = static_cast<Node*>(parent.internalPointer());
        }
        QModelIndex idx = createIndex(row, column, node);
        return idx;
    }
    Q_INVOKABLE void load_file(QString file_path)
    {
        QDomDocument doc(file_path);
        QFile file(file_path);
        if ((!file.open(QIODevice::ReadOnly)) || (!doc.setContent(&file)))
        {
            file.close();
            return;
        }
        QDomElement root_elem = doc.documentElement();
        Node* root_Node = parse(root_elem, nullptr);
    }
};

