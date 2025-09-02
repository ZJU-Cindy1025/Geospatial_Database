#include "Geometry.h"
#include <cmath>
#include <gl/freeglut.h>

#define NOT_IMPLEMENT -1.0

namespace hw6 {

/*
 * Envelope functions
 */
bool Envelope::contain(double x, double y) const {
    return x >= minX && x <= maxX && y >= minY && y <= maxY;
}

bool Envelope::contain(const Envelope &envelope) const {
    // Task 测试Envelope是否包含关系
    // TODO
    if(envelope.minX>=minX&&envelope.maxX<=maxX&&envelope.minY>=minY&&envelope.maxY<=maxY)
        return true;
    return false;
}

bool Envelope::intersect(const Envelope &envelope) const {
    // Task 测试Envelope是否相交
    // TODO
    if(envelope.minX<=maxX&&envelope.maxX>=minX&&envelope.minY<=maxY&&envelope.maxY>=minY)
        return true;
    return false;
}

Envelope Envelope::unionEnvelope(const Envelope &envelope) const {
    // Task 合并两个Envelope生成一个新的Envelope
    // TODO
    double minX1=minX,minY1=minY,maxX1=maxX,maxY1=maxY;
    if(envelope.minX<minX1)
        minX1=envelope.minX;
    if(envelope.minY<minY1)
        minY1=envelope.minY;
    if(envelope.maxX>maxX1)
        maxX1=envelope.maxX;
    if(envelope.maxY>maxY1)
        maxY1=envelope.maxY;
    return Envelope(minX1,maxX1,minY1,maxY1);
}

void Envelope::draw() const {
    glBegin(GL_LINE_STRIP);

    glVertex2d(minX, minY);
    glVertex2d(minX, maxY);
    glVertex2d(maxX, maxY);
    glVertex2d(maxX, minY);
    glVertex2d(minX, minY);

    glEnd();
}

/*
 * Points functions
 */
double Point::distance(const Point *point) const {
    return sqrt((x - point->x) * (x - point->x) +
                (y - point->y) * (y - point->y));
}

double Point::distance(const LineString *line) const {
    double mindist = line->getPointN(0).distance(this);
    for (size_t i = 0; i < line->numPoints() - 1; ++i) {
        double dist = 0;
        double x1 = line->getPointN(i).getX();
        double y1 = line->getPointN(i).getY();
        double x2 = line->getPointN(i + 1).getX();
        double y2 = line->getPointN(i + 1).getY();
        // Task calculate the distance between Point P(x, y) and Line [P1(x1,
        // y1), P2(x2, y2)] (less than 10 lines)
        // TODO
        double vx = x2 - x1;
        double vy = y2 - y1;
        double px1 = x - x1;
        double py1 = y - y1;
        double px2 = x - x2;
        double py2 = y - y2;
        double dot1 = px1 * vx + py1 * vy;
        double dot2 = px2 * vx + py2 * vy;
        if (dot1 <= 0) {
            dist=sqrt(px1 * px1 + py1 * py1);
        }
        else if (dot2 >= 0) {
            dist=sqrt(px2 * px2 + py2 * py2);
        }
        else{
            double dotv = vx * vx + vy * vy;
            double t = dot1 / dotv;
            double px_proj = x1 + t * vx;
            double py_proj = y1 + t * vy;
            double p_proj_x = x - px_proj;
            double p_proj_y = y - py_proj;
            dist=sqrt(p_proj_x * p_proj_x + p_proj_y * p_proj_y);
        }

        if (dist < mindist)
            mindist = dist;
    }
    return mindist;
}

double Point::distance(const Polygon *polygon) const {
    LineString line = polygon->getExteriorRing();
    size_t n = line.numPoints();

    bool inPolygon = false;
    // Task whether Point P(x, y) is within Polygon (less than 15 lines)
    // TODO
    for(int i=0;i<n;i++)
    {
        double x1=line.getPointN(i).getX();
        double y1=line.getPointN(i).getY();
        double x2=line.getPointN((i+1)%n).getX();
        double y2=line.getPointN((i+1)%n).getY();
        if((y1>y)!=(y2>y)){
            double x0=x1+(y-y1)*(x2-x1)/(y2-y1);
            if(x0>x)
                inPolygon=!inPolygon;
        }
    }

    double mindist = 0;
    if (!inPolygon)
        mindist = this->distance(&line);
    return mindist;
}

bool Point::intersects(const Envelope &rect) const {
    return (x >= rect.getMinX()) && (x <= rect.getMaxX()) &&
           (y >= rect.getMinY()) && (y <= rect.getMaxY());
}

void Point::draw() const {
    glBegin(GL_POINTS);
    glVertex2d(x, y);
    glEnd();
}

/*
 * LineString functions
 */
void LineString::constructEnvelope() {
    double minX, minY, maxX, maxY;
    maxX = minX = points[0].getX();
    maxY = minY = points[0].getY();
    for (size_t i = 1; i < points.size(); ++i) 
    {
        maxX = std::max(maxX, points[i].getX());
        maxY = std::max(maxY, points[i].getY());
        minX = std::min(minX, points[i].getX());
        minY = std::min(minY, points[i].getY());
    }
    envelope = Envelope(minX, maxX, minY, maxY);
}

double LineString::distance(const LineString *line) const {
    // 计算线到线的最短距离
    // TODO
    double mindist = line->getPointN(0).distance(this);
    // 遍历线段1的每个端点，分别求其到线段2的最短距离
    for(size_t i=0;i<this->numPoints();i++)
    {
        for(size_t j=0;j<line->numPoints()-1;j++)
        {
            double dist = 0;
            double x1 = line->getPointN(j).getX();
            double y1 = line->getPointN(j).getY();
            double x2 = line->getPointN(j + 1).getX();
            double y2 = line->getPointN(j + 1).getY();
            double x=this->getPointN(i).getX();
            double y=this->getPointN(i).getY();

            dist=fabs((x2-x1)*(y1-y)-(x1-x)*(y2-y1))/sqrt((y2-y1)*(y2-y1)+(x2-x1)*(x2-x1));

            if (dist < mindist)
                mindist = dist;
        }
    }
    // 遍历线段2的每个端点，分别求其到线段1的最短距离
    for(size_t i=0;i<line->numPoints();i++)
    {
        for(size_t j=0;j<this->numPoints()-1;j++)
        {
            double dist = 0;
            double x1 = this->getPointN(j).getX();
            double y1 = this->getPointN(j).getY();
            double x2 = this->getPointN(j + 1).getX();
            double y2 = this->getPointN(j + 1).getY();
            double x=line->getPointN(i).getX();
            double y=line->getPointN(i).getY();

            dist=fabs((x2-x1)*(y1-y)-(x1-x)*(y2-y1))/sqrt((y2-y1)*(y2-y1)+(x2-x1)*(x2-x1));

            if (dist < mindist)
                mindist = dist;
        }
    }
    return mindist;
    return NOT_IMPLEMENT;
}

double LineString::distance(const Polygon *polygon) const {
    // 计算线到多边形的最短距离
    // TODO
    LineString line = polygon->getExteriorRing();
    return distance(&line);

    return NOT_IMPLEMENT;
}

typedef int OutCode;

const int INSIDE = 0; // 0000
const int LEFT = 1;   // 0001
const int RIGHT = 2;  // 0010
const int BOTTOM = 4; // 0100
const int TOP = 8;    // 1000

// Compute the bit code for a point (x, y) using the clip rectangle
// bounded diagonally by (xmin, ymin), and (xmax, ymax)
// ASSUME THAT xmax, xmin, ymax and ymin are global constants.
OutCode ComputeOutCode(double x, double y, double xmin, double xmax,
                       double ymin, double ymax) {
    OutCode code;

    code = INSIDE; // initialised as being inside of [[clip window]]

    if (x < xmin) // to the left of clip window
        code |= LEFT;
    else if (x > xmax) // to the right of clip window
        code |= RIGHT;
    if (y < ymin) // below the clip window
        code |= BOTTOM;
    else if (y > ymax) // above the clip window
        code |= TOP;

    return code;
}

// Cohen–Sutherland clipping algorithm clips a line from
// P0 = (x0, y0) to P1 = (x1, y1) against a rectangle with
// diagonal from (xmin, ymin) to (xmax, ymax).
bool intersectTest(double x0, double y0, double x1, double y1, double xmin,
                   double xmax, double ymin, double ymax) {
    // compute outcodes for P0, P1, and whatever point lies outside the clip
    // rectangle
    OutCode outcode0 = ComputeOutCode(x0, y0, xmin, xmax, ymin, ymax);
    OutCode outcode1 = ComputeOutCode(x1, y1, xmin, xmax, ymin, ymax);
    bool accept = false;

    while (true) {
        if (!(outcode0 | outcode1)) {
            // bitwise OR is 0: both points inside window; trivially accept and
            // exit loop
            accept = true;
            break;
        } else if (outcode0 & outcode1) {
            // bitwise AND is not 0: both points share an outside zone (LEFT,
            // RIGHT, TOP, or BOTTOM), so both must be outside window; exit loop
            // (accept is false)
            break;
        } else {
            // failed both tests, so calculate the line segment to clip
            // from an outside point to an intersection with clip edge
            double x, y;

            // At least one endpoint is outside the clip rectangle; pick it.
            OutCode outcodeOut = outcode0 ? outcode0 : outcode1;

            // Now find the intersection point;
            // use formulas:
            //   slope = (y1 - y0) / (x1 - x0)
            //   x = x0 + (1 / slope) * (ym - y0), where ym is ymin or ymax
            //   y = y0 + slope * (xm - x0), where xm is xmin or xmax
            // No need to worry about divide-by-zero because, in each case, the
            // outcode bit being tested guarantees the denominator is non-zero
            if (outcodeOut & TOP) { // point is above the clip window
                x = x0 + (x1 - x0) * (ymax - y0) / (y1 - y0);
                y = ymax;
            } else if (outcodeOut & BOTTOM) { // point is below the clip window
                x = x0 + (x1 - x0) * (ymin - y0) / (y1 - y0);
                y = ymin;
            } else if (outcodeOut &
                       RIGHT) { // point is to the right of clip window
                y = y0 + (y1 - y0) * (xmax - x0) / (x1 - x0);
                x = xmax;
            } else if (outcodeOut &
                       LEFT) { // point is to the left of clip window
                y = y0 + (y1 - y0) * (xmin - x0) / (x1 - x0);
                x = xmin;
            }

            // Now we move outside point to intersection point to clip
            // and get ready for next pass.
            if (outcodeOut == outcode0) {
                x0 = x;
                y0 = y;
                outcode0 = ComputeOutCode(x0, y0, xmin, xmax, ymin, ymax);
            } else {
                x1 = x;
                y1 = y;
                outcode1 = ComputeOutCode(x1, y1, xmin, xmax, ymin, ymax);
            }
        }
    }
    return accept;
}

bool LineString::intersects(const Envelope &rect) const {
    double xmin = rect.getMinX();
    double xmax = rect.getMaxX();
    double ymin = rect.getMinY();
    double ymax = rect.getMaxY();

    for (size_t i = 1; i < points.size(); ++i)
        if (intersectTest(points[i - 1].getX(), points[i - 1].getY(),
                          points[i].getX(), points[i].getY(), xmin, xmax, ymin,
                          ymax))
            return true;
    return false;
}

void LineString::draw() const {
    glBegin(GL_LINE_STRIP);
    for (size_t i = 0; i < points.size(); ++i)
        glVertex2d(points[i].getX(), points[i].getY());
    glEnd();
}

void LineString::print() const {
    std::cout << "LineString(";
    for (size_t i = 0; i < points.size(); ++i) {
        if (i != 0)
            std::cout << ", ";
        std::cout << points[i].getX() << " " << points[i].getY();
    }
    std::cout << ")";
}

/*
 * Polygon
 */
double Polygon::distance(const Polygon *polygon) const {
    return std::min(exteriorRing.distance(polygon),
                    polygon->getExteriorRing().distance(this));
}

bool Polygon::intersects(const Envelope &rect) const {
    // 判断多边形是否与矩形包围盒相交
    // TODO
    if(exteriorRing.intersects(rect))
        return true;
    else return false;
}

void Polygon::draw() const { exteriorRing.draw(); }

void Polygon::print() const {
    std::cout << "Polygon(";
    for (size_t i = 0; i < exteriorRing.numPoints(); ++i) {
        if (i != 0)
            std::cout << ", ";
        Point p = exteriorRing.getPointN(i);
        std::cout << p.getX() << " " << p.getY();
    }
    std::cout << ")";
}

} // namespace hw6
