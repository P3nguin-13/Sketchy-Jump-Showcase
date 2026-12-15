#pragma once
#include "raylib.h"
#include <vector>
#include <algorithm>
#include <cmath>
#include <limits>

// Platforms have one-way top surfaces, matching the existing rectangle movement.
class Platform
{
public:
    virtual ~Platform() = default;
    virtual void Draw() const = 0;
    virtual bool Collides(Vector2 point) const = 0;
    virtual Rectangle Bounds() const = 0;
    virtual void TranslateY(float amount) = 0;
    virtual bool SurfaceAt(float x, float& y) const = 0;
    virtual bool Landing(Vector2 from, Vector2 to, Vector2& contact) const = 0;
};

class PolygonPlatform : public Platform
{
    std::vector<Vector2> points;
    static float Cross(Vector2 a, Vector2 b, Vector2 c)
    { return (b.x-a.x)*(c.y-a.y)-(b.y-a.y)*(c.x-a.x); }
    bool TopEdge(Vector2 a, Vector2 b) const
    {
        // Vertices are normalized to positive signed area in screen coordinates.
        const float dx=b.x-a.x, dy=b.y-a.y;
        return dx > 0.001f && dx / std::sqrt(dx*dx+dy*dy) >= 0.25f;
    }
public:
    explicit PolygonPlatform(std::vector<Vector2> vertices) : points(std::move(vertices))
    {
        float area=0;
        for (size_t i=0;i<points.size();++i) {auto a=points[i],b=points[(i+1)%points.size()];area+=a.x*b.y-b.x*a.y;}
        if(area<0)std::reverse(points.begin(),points.end());
    }
    const std::vector<Vector2>& Points() const { return points; }
    Rectangle Bounds() const override
    {
        float left=points[0].x,right=left,top=points[0].y,bottom=top;
        for(auto p:points){left=std::min(left,p.x);right=std::max(right,p.x);top=std::min(top,p.y);bottom=std::max(bottom,p.y);}
        return {left,top,right-left,bottom-top};
    }
    void TranslateY(float amount) override {for(auto& p:points)p.y+=amount;}
    bool Collides(Vector2 p) const override
    {
        bool inside=false;
        for(size_t i=0,j=points.size()-1;i<points.size();j=i++)
        {
            auto a=points[j],b=points[i];
            if(std::fabs(Cross(a,b,p))<0.001f && p.x>=std::min(a.x,b.x)-0.001f && p.x<=std::max(a.x,b.x)+0.001f && p.y>=std::min(a.y,b.y)-0.001f && p.y<=std::max(a.y,b.y)+0.001f)return true;
            if((a.y>p.y)!=(b.y>p.y) && p.x<(b.x-a.x)*(p.y-a.y)/(b.y-a.y)+a.x)inside=!inside;
        }
        return inside;
    }
    bool SurfaceAt(float x,float& y) const override
    {
        bool found=false;y=std::numeric_limits<float>::max();
        for(size_t i=0;i<points.size();++i)
        {
            auto a=points[i],b=points[(i+1)%points.size()];
            if(!TopEdge(a,b)||x<a.x-0.001f||x>b.x+0.001f)continue;
            float height=a.y+(b.y-a.y)*(x-a.x)/(b.x-a.x);
            if(height<y){y=height;found=true;}
        }
        return found;
    }
    bool Landing(Vector2 from,Vector2 to,Vector2& contact) const override
    {
        bool found=false;float earliest=2;
        for(size_t i=0;i<points.size();++i)
        {
            auto a=points[i],b=points[(i+1)%points.size()];if(!TopEdge(a,b))continue;
            float before=Cross(a,b,from),after=Cross(a,b,to);
            if(before>0.01f||after<-0.01f||after-before<=0.000001f)continue;
            float t=std::max(0.0f,std::min(1.0f,-before/(after-before)));
            Vector2 hit={from.x+(to.x-from.x)*t,from.y+(to.y-from.y)*t};
            if(hit.x<a.x-0.001f||hit.x>b.x+0.001f||t>=earliest)continue;
            earliest=t;contact=hit;found=true;
        }
        return found;
    }
    void Draw() const override
    {
        // Ear clipping fills simple concave polygons as well as convex slopes.
        std::vector<Vector2> remaining=points;
        while(remaining.size()>2)
        {
            bool clipped=false;
            for(size_t i=0;i<remaining.size();++i)
            {
                auto a=remaining[(i+remaining.size()-1)%remaining.size()],b=remaining[i],c=remaining[(i+1)%remaining.size()];
                if(Cross(a,b,c)<=0.0001f)continue;
                bool occupied=false;
                for(size_t k=0;k<remaining.size();++k)
                {
                    if(k==i||k==(i+remaining.size()-1)%remaining.size()||k==(i+1)%remaining.size())continue;
                    auto p=remaining[k];if(Cross(a,b,p)>=-0.0001f&&Cross(b,c,p)>=-0.0001f&&Cross(c,a,p)>=-0.0001f){occupied=true;break;}
                }
                if(occupied)continue;
                DrawTriangle(a,c,b,LIGHTGRAY);
                remaining.erase(remaining.begin()+i);clipped=true;break;
            }
            if(!clipped)break;
        }
        for(size_t i=0;i<points.size();++i)DrawLineV(points[i],points[(i+1)%points.size()],DARKGRAY);
    }
};

class RectanglePlatform : public PolygonPlatform
{
public:
    explicit RectanglePlatform(Rectangle rect) : PolygonPlatform({{rect.x,rect.y},{rect.x+rect.width,rect.y},{rect.x+rect.width,rect.y+rect.height},{rect.x,rect.y+rect.height}}) {}
};
