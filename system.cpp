#include<algorithm>
#include<vector>
#include<fstream>
#include<string>
#include<iostream>
class StuManager;
class CourseManager;
class GradeManager;
using namespace std;
// 数据录入，更改，查询，删除
// 学生， 课程， 成绩

class Manager
{
public:
	virtual void entry() {}
	virtual void change(GradeManager* t) {}
	virtual void enqury(int) {}
	virtual void remove(GradeManager* t) {}
	virtual void save() {}
	virtual ~Manager() = default;
};

// 学生信息
class StuInfo
{
private:
	uint64_t id;
	string name,clas;
	char sex;
public:
	inline uint64_t getsid() const { return id; }
	inline void setsid(uint64_t t) { id = t; }
	inline string getname() { return name; }
	inline void setname(string t) { name = t; }
	inline string getclas() const { return clas; }
	inline void setclas(string t) { clas = t; }
	inline char getsex() const { return sex; }
	inline void setsex(char t) { sex = t; }
	friend ifstream& operator>> (ifstream& is, StuInfo& s);
};

// 课程信息
class CourseInfo
{
private:
	string coursename;
	int  time, cid;
	float credit;
public:
	inline int getcid() { return cid; }
	inline string getcoursename() { return coursename; }
	inline float getcredit() { return credit; }
	inline int gettime() { return time; }
	inline void setcid(int id) { this->cid = id; }
	inline void setcoursename(string name) { this->coursename = name; }
	inline void setcredit(float credit) { this->credit = credit; }
	inline void settime(int time) { this->time = time; }
	friend ifstream& operator>> (ifstream& is, CourseInfo& c);
};

// 成绩信息
class GradeInfo :virtual public StuInfo, virtual public CourseInfo
{
private:
	string grade;
public:
	inline void setgrade(string grade_s) { this->grade = grade_s; }
	inline string getgrade() { return grade; }
	friend ifstream& operator>> (ifstream& is, GradeInfo& g);
};

ifstream& operator>> (ifstream& is, StuInfo& s)
{
	is >> s.id >> s.name >> s.clas >> s.sex;
	return is;
}
class StuManager :public Manager
{
private:
	vector<StuInfo> s;

	// 输入学号（判断存在）
	uint64_t entrynum()
	{
		uint64_t num;
		while (1)
		{
			cout << "请输入学号" << endl;
			bool isexist = false;
			cin >> num;

			// 遍历判断学号是否存在
			for (vector<StuInfo>::iterator it = s.begin(); it != s.end(); it++)
			{
				if ((*it).getsid() == num)
				{
					isexist = true;
					break;
				}
			}
			if (!isexist)
			{
				cout << "没有这个学号，请重新输入" << endl;
				system("pause");
			}
			else
			{
				break;
			}
		}
		return num;
	}

	//// 查找num学号序号
	//int findindex(uint64_t num)
	//{
	//	int index = 0;
	//	for (vector<StuInfo>::iterator it = s.begin(); it != s.end(); it++)
	//	{
	//		if ((*it).getid() == num)
	//			break;
	//		index++;
	//	}
	//	return index;
	//}
public:
	void updatesid(uint64_t id_1, GradeManager* grademanager, uint64_t id_2);

	void save()
	{
		ofstream os("stuinfo.txt");
		if (!os)
		{
			cerr << "打开文件失败!" << endl;
		}
		os << "学号\t\t\t\t\t姓名\t\t班级\t\t\t性别" << endl;
		for (vector<StuInfo>::iterator it = s.begin(); it != s.end(); it++)
		{
			os << (*it).getsid() << "\t\t" << (*it).getname() << "\t" << (*it).getclas() << "\t\t" << (*it).getsex() << endl;
		}
		os.close();
	}

	StuManager()
	{
		ifstream ifs("stuinfo.txt");
		if (ifs.is_open() == false)
		{
			cout << "文件正在创建" << endl;
			ifs.close();
			ofstream ofs("stuinfo.txt");
			ofs << "学号\t\t\t\t\t姓名\t\t班级\t\t\t性别" << endl;
			ofs.close();
		}
		else
		{
			string t;
			StuInfo stu;
			getline(ifs, t);
			
			while (ifs >> stu)
			{
				s.push_back(stu);
			}

			ifs.close();
		}
	}

	~StuManager() {}

	inline vector<StuInfo>* getvStuInfo() { return &s; }
	inline void setvStuInfo(vector<StuInfo> t) { s = t; }

	virtual void entry()
	{
		StuInfo newStu; // 创建一个新学生对象
		while (1)
		{
			cout << "请输入学号" << endl;
			uint64_t sid;
			bool isrepeat = false;
			cin >> sid;

			// 遍历除重
			for (vector<StuInfo>::iterator it = s.begin(); it != s.end(); it++)
			{
				if ((*it).getsid() == sid)
				{
					isrepeat = true;
					break;
				}
			}
			if (!isrepeat)
			{
				newStu.setsid(sid);
				break;
			}
			else
			{
				cout << "输入了重复的学号，请重新输入" << endl;
				system("pause");
				system("cls");
			}
		}

		cout << "请输入姓名" << endl;
		string n;
		cin >> n;
		newStu.setname(n);

		cout << "请输入班级" << endl;
		string c;
		cin >> c;
		newStu.setclas(c);

		cout << "请输入性别(M/F)" << endl;
		char gender;
		cin >> gender;
		newStu.setsex(gender);

		s.push_back(newStu); // 将新学生添加到 vector
	}

	virtual void change(GradeManager* gm)
	{
		uint64_t sid = entrynum();
		vector<StuInfo>::iterator it = find_if(s.begin(), s.end(), [sid](StuInfo& s) {return s.getsid() == sid; });

		while (1)
		{
			cout << "请输入要修改的学号" << endl;
			uint64_t t;
			bool isrepeat = false;
			cin >> t;

			// 遍历除重
			for (vector<StuInfo>::iterator it = s.begin(); it != s.end(); it++)
			{
				if ((*it).getsid() == t)
				{
					isrepeat = true;
					break;
				}
			}
			if (!isrepeat)
			{
				(*it).setsid(t);
				updatesid(sid, gm, t);
				break;
			}
			else
			{
				cout << "输入了重复的学号，请重新输入" << endl;
				system("pause");
				system("cls");
			}
		}

		string name;
		cout << "请输入更改的姓名：" << endl;
		cin >> name;
		(*it).setname(name);

		string clas;
		cout << "请输入更改的班级：" << endl;
		cin >> clas;
		(*it).setclas(clas);

		char sex;
		cout << "请输入更改的性别(M/F)：" << endl;
		cin >> sex;
		(*it).setsex(sex);
	}

	virtual void enqury(int)
	{
		uint64_t sid = entrynum();
		vector<StuInfo>::iterator it = find_if(s.begin(), s.end(), [sid](StuInfo& s) {return s.getsid() == sid; });
		if (it == s.end())
		{
			cout << "不存在该学生" << endl;
		}
		else
		{
			cout << "学号：" << sid << "\t" << "姓名：" << (*it).getname() << "\t"
				<< "班级：" << (*it).getclas() << "\t" << "性别：" << (*it).getsex() << "\t" << endl;
		}
		system("pause");
	}

	virtual void remove(GradeManager* t);
};

ifstream& operator>> (ifstream& is, CourseInfo& c)
{
	is >> c.cid >> c.coursename >> c.credit >> c.time;
	return is;
}
class CourseManager:public Manager
{
private:
	vector<CourseInfo>c;
	// 输入课程号（判断存在）
	int entrynum()
	{
		int num;
		while (1)
		{
			cout << "请输入课程号" << endl;
			bool isexist = false;
			cin >> num;

			// 遍历判断学号是否存在
			for (vector<CourseInfo>::iterator it = c.begin(); it != c.end(); it++)
			{
				if ((*it).getcid() == num)
				{
					isexist = true;
					break;
				}
			}
			if (!isexist)
			{
				cout << "没有这个课程号，请重新输入" << endl;
				system("pause");
			}
			else
			{
				break;
			}
		}
		return num;
	}
public:
	void updatecid(int id_1, GradeManager* grademanager, int id_2);

	void save()
	{
		ofstream os("courseinfo.txt");
		if (!os)
		{
			cerr << "打开文件失败" << endl;
		}
		os << "课程号\t\t课程名称\t\t\t\t\t\t学分\t学时" << endl;
		for (vector<CourseInfo>::iterator it = c.begin(); it != c.end(); it++)
		{
			os << (*it).getcid() << "\t" << (*it).getcoursename() << "\t\t\t\t\t" << (*it).getcredit() << "\t " << (*it).gettime() << endl;
		}
		os.close();
	}
	
	CourseManager()
	{
		ifstream ifs("courseinfo.txt");
		if (ifs.is_open() == false)
		{
			cout << "文件正在创建" << endl;
			ifs.close();
			ofstream ofs("courseinfo.txt");
			ofs << "课程号\t\t课程名称\t\t\t\t\t\t学分\t 学时" << endl;
			ofs.close();
		}
		else
		{
			string t;
			CourseInfo course;
			getline(ifs, t);

			while (ifs >> course)
			{
				c.push_back(course);
			}

			ifs.close();
		}
	}
	
	~CourseManager(){}
	
	inline vector<CourseInfo>* getvCourseInfo() { return &c; }
	inline void setvCourseInfo(vector<CourseInfo> t) { c = t; }

	void entry()
	{
		CourseInfo newCourse; // 创建一个新课程对象
		while (1)
		{
			cout << "请输入课程号" << endl;
			int t;
			bool isrepeat = false;
			cin >> t;

			// 遍历除重
			for (vector<CourseInfo>::iterator it = c.begin(); it != c.end(); it++)
			{
				if ((*it).getcid() == t)
				{
					isrepeat = true;
					break;
				}
			}
			if (!isrepeat)
			{
				newCourse.setcid(t);
				break;
			}
			else
			{
				cout << "输入了重复的课程号，请重新输入" << endl;
				system("pause");
				system("cls");
			}
		}

		cout << "请输入课程名称" << endl;
		string n;
		cin >> n;
		newCourse.setcoursename(n);

		cout << "请输入学分" << endl;
		float credit;
		cin >> credit;
		newCourse.setcredit(credit);

		cout << "请输入学时" << endl;
		int time;
		cin >> time;
		newCourse.settime(time);

		c.push_back(newCourse); // 将新学生添加到 vector
	}
	
	void change(GradeManager* t)
	{
		int id_1 = entrynum();
		vector<CourseInfo>::iterator it = find_if(c.begin(), c.end(), [id_1](CourseInfo& c) {return c.getcid() == id_1;});

		while (1)
		{
			cout << "请输入要更改的课程号" << endl;
			int id_2;
			bool isrepeat = false;
			cin >> id_2;

			// 遍历除重
			for (vector<CourseInfo>::iterator it = c.begin(); it != c.end(); it++)
			{
				if ((*it).getcid() == id_2)
				{
					isrepeat = true;
					break;
				}
			}
			if (!isrepeat)
			{
				(*it).setcid(id_2);
				updatecid(id_1, t, id_2);
				break;
			}
			else
			{
				cout << "输入了重复的课程号，请重新输入" << endl;
				system("pause");
				system("cls");
			}
		}

		string name;
		cout << "请输入更改的课程名称：" << endl;
		cin >> name;
		(*it).setcoursename(name);

		float credit;
		cout << "请输入更改的学分：" << endl;
		cin >> credit;
		(*it).setcredit(credit);

		int time;
		cout << "请输入更改的学时：" << endl;
		cin >> time;
		(*it).settime(time);
	}
	
	void enqury(int)
	{
		int id = entrynum();
		vector<CourseInfo>::iterator it = find_if(c.begin(), c.end(), [id](CourseInfo& c) {return c.getcid() == id;});
		if (it == c.end())
		{
			cout << "不存在该课程" << endl;
		}
		else
		{
			cout << "课程号：" << id << "\t" << "课程名称：" << (*it).getcoursename() << "\t"
				<< "学分：" << (*it).getcredit() << "\t" << "学时：" << (*it).gettime() << "\t" << endl;
		}
		system("pause");
	}
	
	void remove(GradeManager* t);
};

ifstream& operator>> (ifstream& is, GradeInfo& gradeinfo)
{
	uint64_t sid;
	is >> sid;
	gradeinfo.setsid(sid);

	int cid;
	is >> cid;
	gradeinfo.setcid(cid);

	string grade;
	is >> grade;
	gradeinfo.setgrade(grade);

	return is;
}
class GradeManager :public Manager
{
private:
	vector<GradeInfo>g;
	StuManager sm;
	CourseManager cm;


	// 输入学号（判断在grade里存在）
	uint64_t entrysid()
	{
		uint64_t num;
		while (1)
		{
			cout << "请输入学号" << endl;
			bool isexist = false;
			cin >> num;

			// 遍历判断学号是否存在
			for (vector<GradeInfo>::iterator it = g.begin(); it != g.end(); it++)
			{
				if ((*it).getsid() == num)
				{
					isexist = true;
					break;
				}
			}
			if (!isexist)
			{
				cout << "没有这个学号，请重新输入" << endl;
				system("pause");
			}
			else
			{
				break;
			}
		}
		return num;
	}

	// 输入课程号（判断在grade里存在）
	int entrycid()
	{
		int num;
		while (1)
		{
			cout << "请输入课程号" << endl;
			bool isexist = false;
			cin >> num;

			// 遍历判断学号是否存在
			for (vector<GradeInfo>::iterator it = g.begin(); it != g.end(); it++)
			{
				if ((*it).getcid() == num)
				{
					isexist = true;
					break;
				}
			}
			if (!isexist)
			{
				cout << "没有这个课程号，请重新输入" << endl;
				system("pause");
			}
			else
			{
				break;
			}
		}
		return num;
	}

	// 录入学号和课程号
	GradeInfo entryInfo()
	{
		GradeInfo newGrade;

		while (1)
		{
			cout << "请输入学号" << endl;
			uint64_t sid;
			bool isrepeat_1 = false;
			bool isexist = false;
			cin >> sid;

			// 在grade里是否重复
			for (vector<GradeInfo>::iterator it = g.begin(); it != g.end(); it++)
			{
				if ((*it).getsid() == sid)
				{
					isrepeat_1 = true;
					break;
				}
			}

			// 在stuinfo里是否存在
			for (vector<StuInfo>::iterator it = sm.getvStuInfo()->begin(); it != sm.getvStuInfo()->end(); it++)
			{
				if ((*it).getsid() == sid)
				{
					isexist = true;
				}
			}

			if (!isexist)
			{
				cout << "不存在这个学号" << endl;
				continue;
			}
			newGrade.setsid(sid);

			cout << "请输入课程号" << endl;
			int cid;
			bool isrepeat_2 = false;
			isexist = false;
			cin >> cid;

			// 在grade里是否重复
			for (vector<GradeInfo>::iterator it = g.begin(); it != g.end(); it++)
			{
				if ((*it).getcid() == cid)
				{
					isrepeat_2 = true;
					break;
				}
			}

			// 在courseinfo里是否存在
			for (vector<CourseInfo>::iterator it = cm.getvCourseInfo()->begin(); it != cm.getvCourseInfo()->end(); it++)
			{
				if ((*it).getcid() == cid)
				{
					isexist = true;
				}
			}

			if (!isexist)
			{
				cout << "不存在这个课程号" << endl;
				continue;
			}
			newGrade.setcid(cid);

			if (isrepeat_1 && isrepeat_2)
			{
				cout << "重复输入课程号" << endl;
				system("pause");
				continue;
			}
			else
			{
				break;
			}
		}
		
		return newGrade;
	}

	void save()
	{
		ofstream os("grade.txt");
		os << "学号\t\t\t\t\t课程号\t成绩" << endl;
		for (vector<GradeInfo>::iterator it = g.begin(); it != g.end(); it++)
		{
			os << (*it).getsid() << "\t\t" << (*it).getcid() << '\t' << (*it).getgrade() << endl;
		}
		os.close();
	}
public:
	friend void StuManager::updatesid(uint64_t id_1, GradeManager* grademanager, uint64_t id_2);
	friend void CourseManager::updatecid(int id_1, GradeManager* grademanager, int id_2);

	vector<GradeInfo>* getvGradeManager() { return &g; }

	GradeManager()
	{
		ifstream ifs("grade.txt");
		if (ifs.is_open() == false)
		{
			cout << "文件正在创建" << endl;
			ifs.close();
			ofstream ofs("grade.txt");
			ofs << "学号\t\t\t\t\t课程号\t成绩" << endl;
			ofs.close();
		}
		else
		{
			string t;
			GradeInfo grade;
			getline(ifs, t);

			while (ifs >> grade)
			{
				g.push_back(grade);
			}

			ifs.close();
		}
	}

	~GradeManager() {}

	void entry()
	{
		GradeInfo grade = entryInfo();

		string t;
		cout << "请输入成绩(百分制或五级分制)" << endl;
		cin >> t;
		grade.setgrade(t);

		g.push_back(grade);
	}

	void change(GradeManager*)
	{
		uint64_t sid = entrysid();
		int cid = entrycid();
		vector<GradeInfo>::iterator it = find_if(g.begin(), g.end(), [sid, cid](GradeInfo& t) {return (sid == t.getsid()) && (cid == t.getcid()); });

		string t;
		cout << "请输入要更改的成绩" << endl;
		cin >> t;
		
		(*it).setgrade(t);
	}

	void remove(GradeManager*)
	{
		uint64_t sid = entrysid();
		int cid = entrycid();
		vector<GradeInfo>::iterator it = find_if(g.begin(), g.end(), [sid, cid](GradeInfo& g) {return (sid == g.getsid()) && (cid == g.getcid()); });

		g.erase(it);
	}

	void enqury(int choice)
	{
		switch (choice)
		{
		// 根据学号查询所有课程成绩
		case 1:
		{
			uint64_t sid = entrysid();
			for_each(g.begin(), g.end(), [sid](GradeInfo& t) {
				if (sid == t.getsid())
				{
					cout << "课程号" << t.getcid() << '\t'
						<< "成绩：" << t.getgrade() << endl;
				}
				});
			/*vector<GradeInfo>::iterator it = g.begin();
			while ((it = find_if(it, g.end(), [sid](GradeInfo& g) {return sid == g.getsid(); })) != g.end())
			{
				cout << "课程号：" << (*it).getcid() << "\t"
					<< "成绩：" << (*it).getgrade() << endl;
				it++;
			}*/
			system("pause");
			break;
		}
		// 根据课程号查询所有学生成绩
		case 2:
		{
			int cid = entrycid();
			for_each(g.begin(), g.end(), [cid](GradeInfo& t) {
				if (t.getcid() == cid)
				{
					cout << "学生号：" << t.getsid() << "\t"
						<< "成绩：" << t.getgrade() << endl;
				}
				});
			/*vector<GradeInfo>::iterator it = g.begin();
			while ((it = find_if(it, g.end(), [cid](GradeInfo& g) {return cid == g.getcid(); })) != g.end())
			{
				cout << "学生号：" << (*it).getsid() << "\t"
					<< "成绩：" << (*it).getgrade() << endl;
				it++;
			}*/
			system("pause");
			break;
		}
		// 统计某班级不及格学生的名单
		case 3:
		{
			string clas;
			cout << "请输入班级：" << endl;
			cin >> clas;
			vector<StuInfo>::iterator it = sm.getvStuInfo()->begin();// 从学生信息
			cout << "不及格学生有：" << endl;
			while ((it = find_if(it, sm.getvStuInfo()->end(), [clas](StuInfo& t) {return clas == t.getclas(); })) != sm.getvStuInfo()->end())
			{
				uint64_t sid = (*it).getsid();// 学生信息里获取唯一变量sid
				
				vector<GradeInfo>::iterator git = g.begin(); // 利用共用的唯一sid
				while((git = find_if(git, g.end(), [sid](GradeInfo& t) {return t.getsid() == sid; })) != g.end())
				{
					string grade = (*git).getgrade();// 通过sid在成绩信息里查找成绩
					if ((grade >= "0" && grade < "60") || grade == "不及格")
					{
						cout << (*it).getname() << endl;
						break;
					}
					git++;
				}

				it++;
			}
			system("pause");
			break;
		}
		// 统计某门课程各成绩段（如不及格、及格、中等、良好、优秀）的人数及百分比。
		case 4:
		{
			int cid = entrycid();

			int fail = 0, pass = 0, medium = 0, good = 0, excellent = 0, sum = 0;
			for (vector<GradeInfo>::iterator it = g.begin(); it != g.end(); it++)
			{
				if ((*it).getcid() != cid)
					continue;

				string t = (*it).getgrade();
				 sum++;
				if ((t >= "0" && t < "60") || t == "不及格")
				{
					fail++;
				}

				else if ((t >= "60" && t < "70") || t == "及格")
				{
					pass++;
				}

				else if ((t >= "70" && t < "80") || t == "中等")
				{
					medium++;
				}

				else if ((t >= "80" && t < "90") || t == "良好")
				{
					good++;
				}

				else if ((t >= "90") || t == "优秀")
				{
					excellent++;
				}

				else
				{
					cout << "成绩输入错误" << endl;
				}
			}

			cout << "不及格人数：" << fail << '\t';
			cout << "不及格百分比：" << static_cast<float>(fail) / sum << endl;
			cout << "及格人数：" << pass << '\t';
			cout << "及格百分比：" << static_cast<float>(pass) / sum << endl;
			cout << "中等人数：" << medium << '\t';
			cout << "中等百分比：" << static_cast<float>(medium) / sum << endl;
			cout << "良好人数：" << good << '\t';
			cout << "良好百分比：" << static_cast<float>(good) / sum << endl;
			cout << "优秀人数：" << excellent << '\t';
			cout << "优秀百分比：" << static_cast<float>(excellent) / sum << endl;
			system("pause");
			break;
		}
		}
	}
};

void StuManager::updatesid(uint64_t id_1, GradeManager* t, uint64_t id_2)
{
	vector<GradeInfo>* grademanager = t->getvGradeManager();
	vector<GradeInfo>::iterator it = grademanager->begin();
	while ((it = find_if(it, grademanager->end(), [id_1](GradeInfo& t) {return t.getsid() == id_1; })) != grademanager->end())
	{
		(*it).setsid(id_2);
		it++;
	}
}

void CourseManager::updatecid(int id_1, GradeManager* t, int id_2)
{
	vector<GradeInfo>* grademanager = t->getvGradeManager();
	vector<GradeInfo>::iterator it = grademanager->begin();
	while ((it = find_if(it, grademanager->end(), [id_1](GradeInfo& t) {return t.getcid() == id_1; })) != grademanager->end())
	{
		(*it).setcid(id_2);
		it++;
	}
}

void StuManager::remove(GradeManager* t)
{
	uint64_t sid = entrynum();
	vector<StuInfo>::iterator it = find_if(s.begin(), s.end(), [sid](StuInfo& s) {return s.getsid() == sid; });
	s.erase(it);

	vector<GradeInfo>* grade = t->getvGradeManager();
	vector<GradeInfo>::iterator newEnd = remove_if(grade->begin(), grade->end(),
		[sid](GradeInfo& gi) { return gi.getsid() == sid; });
	grade->erase(newEnd, grade->end());
}

void CourseManager::remove(GradeManager* t)
{
	int cid = entrynum();
	vector<CourseInfo>::iterator it = find_if(c.begin(), c.end(), [cid](CourseInfo& c) {return c.getcid() == cid; });
	c.erase(it);
	
	vector<GradeInfo>* grade = t->getvGradeManager();
	vector<GradeInfo>::iterator newEnd = remove_if(grade->begin(), grade->end(),
		[cid](GradeInfo& gi) { return gi.getcid() == cid; });
	grade->erase(newEnd, grade->end());
	
}

// 菜单界面
class table
{
public:
	StuManager* SM = new StuManager();
	CourseManager* CM = new CourseManager();
	GradeManager* GM = new GradeManager();
	vector<Manager*> M;
	table()
	{
		M.push_back(SM);
		M.push_back(CM);
		M.push_back(GM);
	}
	
	~table() 
	{
		M[0]->save();
		M[1]->save();
		M[2]->save();
		delete SM;
		delete CM;
		delete GM;
	}
	
	void entry()
	{
		cout << "请输入:" << endl;
		int choice;
		cin >> choice;
		switch (choice)
		{
		case 1: 
			M[0]->entry();
			break;
		case 2:
			M[1]->entry();
			break;
		case 3:
			M[2]->entry();
			break;
		case 4:
			system("cls");
			return;
		}
	}
	
	void change()
	{
		cout << "请输入:" << endl;
		int choice;
		cin >> choice;
		switch (choice)
		{
		case 1:
			M[0]->change(GM);
			break;
		case 2:
			M[1]->change(GM);
			break;
		case 3:
			M[2]->change(GM);
			break;
		case 4:
			system("cls");
			return;
		}
	}
	
	void enqury()
	{
		cout << "请输入:" << endl;
		int choice;
		cin >> choice;
		switch (choice)
		{
		case 1:
			M[0]->enqury(0);
			break;
		case 2:
			M[1]->enqury(0);
			break;
		case 3:
			M[2]->enqury(1);
			break;
		case 4:
			M[2]->enqury(2);
			break;
		case 5:
			M[2]->enqury(3);
			break;
		case 6:
			M[2]->enqury(4);
			break;
		case 7:
			system("cls");
			return;
		}
	}
	
	void remove()
	{
		cout << "请输入:" << endl;
		int choice;
		cin >> choice;
		switch (choice)
		{
		case 1:
			M[0]->remove(GM);
			break;
		case 2:
			M[1]->remove(GM);
			break;
		case 3:
			M[2]->remove(GM);
			break;
		case 4:
			system("cls");
			return;
		}
	}
	
	void Table()
	{
		while (1)
		{
			cout << "**********************" << endl;
			cout << "**    1、数据录入   **" << endl;
			cout << "**    2、数据更改   **" << endl;
			cout << "**    3、数据查询   **" << endl;
			cout << "**    4、数据删除   **" << endl;
			cout << "**    5、退出系统   **" << endl;
			cout << "**********************" << endl;
			int choice;
			cout << "请输入：" << endl;
			cin >> choice;
			system("cls");
			switch (choice)
			{
			case 1:
				cout << "**********************" << endl;
				cout << "**  1、学生信息录入 **" << endl;
				cout << "**  2、课程信息录入 **" << endl;
				cout << "**  3、成绩信息录入 **" << endl;
				cout << "**      4、后退     **" << endl;
				cout << "**********************" << endl;
				entry();
				system("cls");
				break;
			case 2:
				cout << "**********************" << endl;
				cout << "**  1、学生信息更改 **" << endl;
				cout << "**  2、课程信息更改 **" << endl;
				cout << "**  3、成绩信息更改 **" << endl;
				cout << "**      4、后退     **" << endl;
				cout << "**********************" << endl;
				change();
				system("cls");
				break;
			case 3:
				cout << "**********************" << endl;
				cout << "**  1、学生信息查询 **" << endl;
				cout << "**  2、课程信息查询 **" << endl;
				cout << "**  3、学生成绩查询 **" << endl;
				cout << "**  4、课程成绩查询 **" << endl;
				cout << "** 5、不及格名单统计**" << endl;
				cout << "** 6、成绩段人数统计**" << endl;
				cout << "**      7、后退     **" << endl;
				cout << "**********************" << endl;
				enqury();
				system("cls");
				break;
			case 4:
				cout << "**********************" << endl;
				cout << "**  1、学生信息删除 **" << endl;
				cout << "**  2、课程信息删除 **" << endl;
				cout << "**  3、成绩信息删除 **" << endl;
				cout << "**      4、后退     **" << endl;
				cout << "**********************" << endl;
				remove();
				system("cls");
				break;
			case 5:
				return;
				//exit(0);强制退出，导致析构函数还没有调用就退出了
				//break;
			}
		}
	}
};

int main()
{
	table t;
	t.Table();
	return 0;
}