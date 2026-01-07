#ifndef GROUP_H
#define GROUP_H
#include<QString>
class Group
{
    unsigned no,alreadyCount;
    QString student1,student2,alreadyDetail;
public:
    Group(unsigned _no,QString s1,QString s2=QString("0"),unsigned count=0,QString detail="")
        :no(_no),alreadyCount(count),student1(s1),student2(s2),alreadyDetail(detail){}

    unsigned getNo() const {
        return no;
    }
    QString getStudent1() const{
        return student1;
    }
    QString getStudent2() const{
        return student2;
    }
    unsigned getAlreadyCount() const {
        return alreadyCount;
    }
    QString getAlreadyDetail() const{
        return alreadyDetail;
    }
    void setAlreadyCount(unsigned num){
        alreadyCount = num;
    }
    void setAlreadyDetail(QString str){
        alreadyDetail = str;
    }
};

#endif // GROUP_H
