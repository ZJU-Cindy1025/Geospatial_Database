#include "QuadTree.h"
#include <set>

namespace hw6 {

/*
 * QuadNode
 */
void QuadNode::split(size_t capacity) {
    for (int i = 0; i < 4; ++i) {
        delete children[i];
        children[i] = nullptr;
    }

    // Task construction
    // TODO
    //把一个二叉树结点拆分为四个子节点，每个子节点的包围盒为原节点的四分之一
    children[0]=new QuadNode(Envelope(
        bbox.getMinX(),(bbox.getMinX()+bbox.getMaxX())/2,bbox.getMinY(),(bbox.getMinY()+bbox.getMaxY())/2));
    children[1]=new QuadNode(Envelope(
        (bbox.getMinX()+bbox.getMaxX())/2,bbox.getMaxX(),bbox.getMinY(),(bbox.getMinY()+bbox.getMaxY())/2));
    children[2]=new QuadNode(Envelope(
        bbox.getMinX(),(bbox.getMinX()+bbox.getMaxX())/2,(bbox.getMinY()+bbox.getMaxY())/2,bbox.getMaxY()));
    children[3]=new QuadNode(Envelope(
        (bbox.getMinX()+bbox.getMaxX())/2,bbox.getMaxX(),(bbox.getMinY()+bbox.getMaxY())/2,bbox.getMaxY()));
    //把原节点的几何对象分配到子节点中，如果子节点的几何对象个数大于capacity，则继续拆分
    //如果原节点的几何对象个数小于等于capacity，则不需要拆分，直接返回
    //如果原节点的几何对象个数大于capacity，则需要把原节点的几何对象分配到子节点中，然后清空原节点的几何对象
    for(int i=0;i<features.size();i++){
        for(int j=0;j<4;j++){
            if(children[j]->getEnvelope().intersect(features[i].getGeom()->getEnvelope())){
                children[j]->add(features[i]);
            }
        }
    }
    features.clear();
    for(int i=0;i<4;i++){
        if(children[i]->getFeatureNum()>capacity){
            children[i]->split(capacity);
        }
    }    
}

void QuadNode::countNode(int &interiorNum, int &leafNum) {
    if (isLeafNode()) {
        ++leafNum;
    } else {
        ++interiorNum;
        for (int i = 0; i < 4; ++i)
            children[i]->countNode(interiorNum, leafNum);
    }
}

int QuadNode::countHeight(int height) {
    ++height;
    if (!isLeafNode()) {
        int cur = height;
        for (int i = 0; i < 4; ++i) {
            height = std::max(height, children[i]->countHeight(cur));
        }
    }
    return height;
}

void QuadNode::rangeQuery(const Envelope &rect,
                          std::vector<Feature> &features) {
    if (!bbox.intersect(rect))
        return;

    // Task range query
    // TODO
    //四叉树的范围查询，从this中寻找符合要求的feature存入features中（而不是反过来）
    //如果当前节点是叶子节点，则把当前节点的几何对象加入到候选集中
    if(isLeafNode()){
        for(int i=0;i<this->features.size();i++){
            if(rect.intersect(this->features[i].getGeom()->getEnvelope())){
                features.push_back(this->features[i]);
            }
        }
    }
    //如果当前节点不是叶子节点，则递归查询当前节点的四个子节点
    else{
        for(int i=0;i<4;i++){
            children[i]->rangeQuery(rect,features);
        }
    }
}

QuadNode *QuadNode::pointInLeafNode(double x, double y) {
    // Task NN query
    // TODO
    // 判断当前节点所在的叶节点
    // 如果当前节点是叶子节点，则返回当前节点
    if(isLeafNode()){
        return this;
    }
    // 如果当前节点不是叶子节点，则递归查询当前节点的四个子节点
    else{
        for(int i=0;i<4;i++){
            if(children[i]->getEnvelope().contain(x,y)){
                return children[i]->pointInLeafNode(x,y);
            }
        }
    }
    return nullptr;
}

void QuadNode::draw() {
    if (isLeafNode()) {
        bbox.draw();
    } else {
        for (int i = 0; i < 4; ++i)
            children[i]->draw();
    }
}

/*
 * QuadTree
 */
bool QuadTree::constructTree(const std::vector<Feature> &features) {
    if (features.empty())
        return false;
    // Task construction
    // TODO
    // 根据要素features构建四叉树
    // 1. 计算features的包围盒，作为根节点的包围盒
    bbox=Envelope(features[0].getGeom()->getEnvelope());// 注意此行代码需要更新为features的包围盒，或根节点的包围盒
    for(int i=1;i<features.size();i++){
        bbox=bbox.unionEnvelope(features[i].getGeom()->getEnvelope());
    }
    // 2. 把features的几何对象分配到根节点中
    root=new QuadNode(bbox);
    for(int i=0;i<features.size();i++){
        if(bbox.intersect(features[i].getGeom()->getEnvelope())){
            root->add(features[i]);
            // *这里不能有break，因为题目要求了一个节点可能包含多个要素
        }
    }
    // 如果根节点的几何对象个数大于capacity，则拆分根节点
    if(root->getFeatureNum()>capacity){
        root->split(capacity);
    }
    return true;
}

void QuadTree::countNode(int &interiorNum, int &leafNum) {
    interiorNum = 0;
    leafNum = 0;
    if (root)
        root->countNode(interiorNum, leafNum);
}

void QuadTree::countHeight(int &height) {
    height = 0;
    if (root)
        height = root->countHeight(0);
}

void QuadTree::rangeQuery(const Envelope &rect,
                          std::vector<Feature> &features) {
    features.clear();

    // Task range query
    // TODO
    // 四叉树的范围查询
    root->rangeQuery(rect, features);
    // filter step (选择查询区域与几何对象包围盒相交的几何对象)

    // 注意四叉树区域查询仅返回候选集，精炼步在hw6的rangeQuery中完成
}

bool QuadTree::NNQuery(double x, double y, std::vector<Feature> &features) {
    if (!root || !(root->getEnvelope().contain(x, y)))
        return false;

    // Task NN query
    // TODO
    features.clear();
    // 1. 找到包含查询点的叶节点
    QuadNode* leaf=pointInLeafNode(x,y);
    // 2. 从叶节点开始向上回溯，找到距离查询点最近的几何对象
    double minDist;
    if(leaf->getFeatureNum()==0){
        return false;
    }
    minDist=leaf->getFeature(0).maxDistance2Envelope(x,y);
    for(int i=0;i<leaf->getFeatureNum();i++){
        if(leaf->getFeature(i).maxDistance2Envelope(x,y)<minDist){
            minDist=leaf->getFeature(i).maxDistance2Envelope(x,y);
        }
    }
    //构造查询区域 (x – minDist, x + minDist, y – minDist, y + minDist)，查询几何特征的包围盒与该区域相交的几何特征(filter)，再查询与查询点(x, y)距离最近的几何特征(refinement)
    Envelope searchArea(x-minDist,x+minDist,y-minDist,y+minDist);
    rangeQuery(searchArea,features);
    
    // filter step (选择距离最近的几何对象)
    // 使用maxDistance2Envelope函数得到最短距离的最大值

    // 注意四叉树邻近查询仅返回候选集，精炼步在hw6的NNQuery中完成

    return true;
}

void QuadTree::draw() {
    if (root)
        root->draw();
}

} // namespace hw6
