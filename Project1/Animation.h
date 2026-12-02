#pragma once
#include<easyx.h>
#include<vector>
class Animation
{
public:
	static Animation* create();
	void addImage(const char* filename);//添加图片
	IMAGE* index(size_t i);//获取指定索引的图片
	size_t count()const{ return m_ImageArray.size(); }//获取图片数量
	void setInterval(float interval) { m_Interval = interval; }//设置动画间隔时间
	float getInterval()const { return m_Interval; }//获取动画间隔时间
private:
	float m_Interval =0.0f;      //动画间隔时间
	std::vector<IMAGE> m_ImageArray{};  //图片数组
};

