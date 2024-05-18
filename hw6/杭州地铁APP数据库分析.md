# 杭州地铁APP数据库分析

## 一、需求分析

### 1.1 市场分析

随着杭州市基础设施建设的不断发展，乘坐地铁出行已经成为杭州市民的主要出行方式之一。虽然说高德地图等软件能在地铁的乘坐方案上提供导航指引，但其目前暂时没有与市民卡绑定的刷卡进出站等功能；而常规的杭州市民卡、支付宝等APP虽然能实现刷卡或刷二维码进出站的功能，但其对于地铁线路的查询和导航等却存在一定欠缺。而且，乘客对于车站出入口、卫生间等设施也有一定的查询需求。这时候就需要有一个专业化的、完善的地铁APP来提供较为方便的查询服务。

### 1.2 用户需求分析

#### 车站查询

**查询类型**

查询车站的卫生间、出入口等配套设施

查询车站周边的标志性建筑等地理事物

**数据存储**

车站信息表：存储车站的StationID，名称，途经线路LineID，地理位置Point，内部结构（最基础的Text，或者Text+Image）。访问权限：所有人可访问，仅管理员可编辑（线路开通、站点设施调整等）。

换乘站信息表：存储车站对应两条线路的的FromStationID，ToStationID，途经两条线路的LineID。访问权限：用户不可访问，仅管理员可编辑。

线路信息表：存储线路的LineID，线路名称Name，线路几何形状geometry（Line）。访问权限：用户仅可访问，仅管理员可编辑。

杭州地铁的车站编码规范（Stationid规范）：每条线路设置上行顺序和下行顺序，按照下行顺序，起点站从1开始编号，主线比支线优先编号。例如虾龙圩站是2号线下行第27站，故StationID为0227

**数据与需求的关系**

车站信息表为用户提供了查询车站途经线路、车站内部设施分布、车站周边情况等功能。线路信息表将线路的几何形态体现于地图上，直观地体现线路走向。换乘站信息表将两个同名但属于不同线路的Station联系起来，供后续查询使用。

#### 路线查询

**查询类型**

最少时间乘坐方案查询

最少换乘乘坐方案查询

最短距离乘坐方案查询（票价查询使用的是最短距离）

最少途经站点乘坐方案查询

查询列车的首末班车时间

**注：从高德地图和目前杭州地铁APP的实际情况来看，最少时间乘坐方案实际上就是最少途径站点乘坐方案。这种算法有一定道理，但存在一个问题就是换乘站的等待时间。对于一次换乘而言，等待一班车时间的多少往往会导致总时间发生差异。而由于不同列车行车间隔并不相同，这种等待时间并不稳定。这些将在扩展需求中仔细分析。**

**数据存储**

车站最短距离表：构建一个数据表，存储每两个车站之间的最短距离。因为两个车站的最短距离是固定的，在地铁修建完成后就可以确认。与此同时地铁受到地下线路走位的影响，不一定就严格按照路网铺设，故无法精确计算得到，只能预先存储。访问权限：用户仅可通过其得到票价，仅管理员可编辑（线路开通、站点设施调整等）。

相邻站点行车时间表：存储**相邻**两个站点的StationID1，StationID2，以及列车的运行时间。访问权限：仅管理员可编辑，用户不可查询。

首末班车时间表：对于每个车站，增加首末班车时间属性。访问权限：用户仅可查询，管理员可编辑。

**数据与需求的关系**

通过车站表、线路表、换乘站表可得到最少换乘乘坐方案和最少站点乘坐方案，通过车站最短距离表可以得到任意两个车站的最短距离从而得到票价，通过首末班车时间表可以得到首末班车时间。

#### 列车查询

**查询类型**

进行失物招领查询

进行列车到站时间查询

**数据存储**

列车信息表：对于每一列车，存储其线路号LineID，列车的TrainID，列车型号Type，出厂日期Date，目前所在位置站点StationID。对于每一节车厢，也可存储其CID。

杭州地铁对于车厢CID的定义规范：前两位为线路，例如2号线是02，后两位是列车序号，例如12，最后两位是车厢号，对于6A、6B、6AH类型的车是01-06。TrainID取前四位。

**数据与需求的关系**

通过列车信息表和相邻站点行车时间表，可以查询列车还有多久进站；根据用户记录的车厢编号，可以查询掉落在铁轨上的遗失物。

#### 乘车记录

**查询类型**

查询用户某次乘车的进站站点、出站站点、进站时间、出站时间、票价。

**数据存储**

用户数据表：用户身份证号，姓名，手机号，市民卡号，市民卡余额

乘车记录数据表：用户ID，进站的站点，出站的站点，进站的时间，出站的时间，本次乘坐的费用

**数据与需求的关系**

通过用户数据表可以存储用户的个人信息，以供乘车时核验；通过乘车记录数据表可以记录用户的某次乘车行为，也可以供用户进行检查。

### 1.3 进阶需求分析

#### 末班车换乘攻略查询

末班车换乘相比常规换乘，需要注意部分换乘站点可能会错过末班车的问题，一定要返回一种不会错过末班车的换乘方案。此查询可通过末班车时间表、站点表、换乘站表、相邻站点列车行驶时间表等实现。

#### 最短时间乘坐方案查询

前面提到了，高德地图和杭州地铁APP上的最短时间乘坐方案查询实际上就是最少站点乘坐方案查询。因此要实现真正的最短时间乘坐方案查询，需要考虑从起点出发，**查询到达换乘站的时候该换乘站的目标换乘线路列车到站时间**。这就是换乘站需要等待的时间。再把这些时间和通过查询相邻两站行车时间并相加得到的乘车时间求和，就是真正需要的全程所花时间。但这种时间算法十分复杂，因为需要考虑的因素实在太多。可能对于用户而言意义不大，因为等算法返回结果，列车的位置已经发生较大变化。

## 二、概念设计

### 2.1 实体集类型

**车站实体（Station）**

实体属性是：ID，Name，Location，Facility（车站内部设施），UpFirstTime（上行首班车），UpLastTime（上行末班车），DownFirstTime（下行首班车），DownLastTime（下行末班车）；空间属性是Location；几何类型是Point

**线路实体（Line）**

实体属性是：ID，Name，geom；空间属性是geom ，几何类型是MultiLineString

**用户实体（Passenger）**

实体属性是：ID，Name，Telephone，Citizen_cardID（身份证号），Balance。无空间属性

**乘车记录实体（Trip）**

实体属性是：ID，PassengerID，EnterStation，ExStation，EnterTime，ExTime，cost；外码是PassengerID（Passenger:ID），EnterStation（STATION:ID），ExStation（STATION:ID）无空间属性

**列车实体（Train）**

实体属性是：ID，Type（车型，例如AH），Date（出厂日期）；无空间属性

**车站联系实体（Link）**

实体属性是：FromStation，ToStation，Distance（两个相邻站点的距离），Time（列车行驶相邻站点需要的时间），主码是（FromStation，ToStation），外码是FromStation（STATION:ID），ToStation（STATION:ID）无空间属性

**列车到站实体（Arrive）**

实体属性是：ArriveTime，TrainID，Direction，外码是TrainID（Train:ID）

### 2.2 联系分析

**CONSIST**

LINK和LINE实体之间存在CONSIST联系，联系类型是N:1

**BELONGTO**

LINE和TRAIN实体之间存在BELONGTO联系，联系类型是1:N

**PASSBY**

TRIP和STATION实体之间存在PASSBY联系，联系类型是M:N

**TAKEOF**

TRIP和TRAIN实体之间存在TAKEOF联系，联系类型是M:N

**NEWTRIP**

PASSENGER和TRIP实体之间存在NEWTRIP联系，联系类型是1:N

**TOSTAION**

ARRIVE和STATION实体之间存在TOSATION联系，联系类型是1:1

### 2.3 E-R图

<img src="ER.png">

## 三、逻辑设计

### 3.1 关系转换和实体确认

**CONSIST**

CONSIST关系与N端，即LINK关系合并，得到LINK关系

**BELONGTO**

BELONGTO关系与N端，即TRAIN关系合并，为TRAIN增加一个属性为LineID，作为外码关联LINE，依赖于LINE:ID

**PASSBY**

由于一趟乘车记录，设置进出站站点之后会有多种乘坐模式，故PASSBY关系是不确定的，具体经过哪几个站点无法确认，将其舍去

**TAKEOF**

由于一趟乘车记录，设置进出站站点之后会有多种乘坐模式，故TAKEOF关系难以关联TRIP和TRAIN，将其舍去

**NEWTRIP**

NEWTRIP关系与N端，即TRIP关系合并，作为TRIP的一趟记录，以ID区分

**TOSTAION**

TOSTATION关系与N端，即ARRIVE关系合并，为其添加一个新属性STATIONID，作为外码关联STATION，依赖STATION:ID

### 3.2 BCNF检查和关系表建立

**车站关系表**

关系为Station(ID, StationName, Facility, geom, UpFirstTime, UpLastTime, DownFirstTime, DownLastTime)

函数依赖为

ID->(StationName, Facility, geom, UpFirstTime, UpLastTime, DownFirstTime, DownLastTime)

StationName->(ID, Facility, geom, UpFirstTime, UpLastTime, DownFirstTime, DownLastTime)

geom->(ID, StationName, Facility, UpFirstTime, UpLastTime, DownFirstTime, DownLastTime)

以上函数依赖均符合BCNF，故车站实体为Station(ID, StationName, Facility, geom, UpFirstTime, UpLastTime, DownFirstTime, DownLastTime)，主码为ID

**线路关系表**

关系为Line(ID, LineName, geom)

函数依赖为

ID->(LineName, geom)

geom->(ID, LineName)

以上函数依赖均符合BCNF，故线路实体为Line(ID, LineName, geom)，主码为ID

**用户关系表**

关系为Passenger(ID, PassName, Telephone, Citizen_cardID, Balance)

函数依赖为

ID->(PassName, Telephone, Citizen_cardID, Balance)

Citizen_cardID->(ID, PassName, Telephone, Balance)

Telephone->(ID, PassName, Citizen_cardID, Balance)

以上函数依赖均符合BCNF，故用户实体为Passenger(ID, PassName, Telephone, Citizen_cardID, Balance)，主码为ID

**乘车记录关系表**

关系为Trip(ID, PassengerID, EnterStation, ExStation, EnterTime, ExTime, Cost)

函数依赖为

ID->(PassengerID, EnterStation, ExStation, EnterTime, ExTime, Cost)

(PassengerID, EnterStation, ExStation, EnterTime, ExTime)->(Cost, ID)（考虑超时需要支付最高费用，以及市民卡折扣等因素）

以上函数依赖均符合BCNF，故用户实体为Trip(ID, PassengerID, EnterStation, ExStation, EnterTime, ExTime, Cost)，主码为ID，外码为PassengerID（Passenger:ID），EnterStation（Station:ID），ExStation（Station:ID）

**列车关系表**

关系为Train(ID, TrainType, lineID, date)

函数依赖为

ID->(TrainType, lineID, date)

以上函数依赖均符合BCNF，故线路实体为Train(ID, TrainType, lineID, date)，主码为ID，外码为LineID（Line:ID)

**车站联系关系表**

关系为Link(FromStation, ToStation, LineID, Distance, TimeCost)

函数依赖为

 (FromStation, ToStation)->(lineID, Distance, TimeCost)

 上述依赖均符合BC范式，故关系R为(FromStation, ToStation, lineID, Distance, TimeCost) ，主码为 (FromStation, ToStation)，外码为FromStation（Station:ID），ToStation（Station:ID），lineID（Line:ID）

**列车到站关系表**

关系为Arrive(ArriveTime, TrainID, StationID, Direction)

函数依赖为

(TrainID, ArriveTime)->(StationID, Direction)

(StationID, ArriveTime, Direction)->TrainID

上述依赖均符合BC范式，故关系R为Arrive(ArriveTime, TrainID, StationID, Direction)，主码为(TrainID, ArriveTime) ，外码为TrainID（Train:ID），StationID（Station:ID）

## 四、物理设计

### 4.1 性能要求

在早晚高峰时期，地铁客流量巨大，用户乘车记录表的频繁插入和更新可能会导致出错。可以采取设定一些事务的方式确定用户乘车记录插入的操作顺序，保证逻辑合理数据库的更新可以获得正确的结果。与此同时，优化用户乘车记录数据库的索引，加快查找速度

对于最重要的线路查询，为了加快查询速度，可以优化线路表、相邻站点连接表等数据表的索引。同时为了方便用户进行对比，在完成单次查找之后，使用缓存暂存本次查找结果，以便用户在不同方案间反复对比的时候能够快速得到查询结果

由于列车时刻基本上是以秒为单位的，因此对于行车调度来说，在早晚高峰期数据表的更新一定要及时

### 4.2 索引

车站实体：一般用户通过车站名称和位置访问较多，故对Name、Location属性设置索引

线路实体：用户通过线路名称查询较多，故对Name属性设置索引

用户实体：用户需要通过ID或姓名访问个人信息，同时经常会查询和修改余额，故对ID，Name，Balance属性设置索引

乘车记录实体：用户通过自己的ID查询乘车记录，对票价的查询较多，故对PassengerID和Cost设置索引

列车实体：对该实体的查询和更新极少，故没必要设置索引

车站联系实体：本实体用来作线路规划较多，故对FromStation,ToStation,Distance,Time,LineID均设置索引

列车到站实体：管理员常通过列车查询其运行状况，故对TrainID设置索引

### 4.3 视图

**用户视图**

用户可以看到自身的乘车记录和余额、身份证号等个人信息，但不能看到别人的有关信息

用户可以看到线路图、车站的设施情况和周边环境，可以查询票价和乘坐方案，可以得知列车到站时间，但原则上不能获得列车信息等内部细节信息

**行车调度管理员视图**

行车调度管理员可以看到所有用户的进出站站点和时间以便进行列车调度，但不能看到用户的余额、身份证号等个人信息

行车调度管理员可以看到全线网站点、线路情况和列车到站时间和列车信息

**客服中心工作人员视图**

客服中心工作人员可以查看所有用户的余额、身份证号、余额等个人信息

客服中心工作人员可以看到线路图、车站的设施情况和周边环境，可以查询票价和乘坐方案，可以得知列车到站时间，但原则上不能获得列车信息等内部细节信息

### 4.4 触发器

**提醒触发器**

当用户账户余额少于一定额度时，提醒用户充值

当用户使用查询功能时距离末班车发车时间少于一定限度时，提醒用户不要错过末班车

特殊时期如有部分站点停运，提醒用户特别注意

**删除触发器**

当一个用户注销时，自动删除数据表中所有与该用户有关的数据

**更新触发器**

每天清除30天前的列车到站记录实体所有数据，避免列车到站记录数据表过大

当线网因为新线开通、站点停运等有调整时，及时更新线网中的站点数据

### 4.5 使用权限

**用户**

用户可以查看对应视图中提供的内容，同时**以乘车、充值等方式**更新自己个人的数据

**行车调度管理员**

行车调度管理员可以查看对应视图中提供的内容，同时由于客流限流、站点停运等需求，行车调度管理员可以修改站点图、站点连接图、线路图中的部分内容

**客服中心工作人员**

客服中心工作人员可以查看对应视图中提供的内容，同时根据用户需求，可以**直接修改**乘车记录表和个人信息表中有误的数据

## 五、数据库实施

### 5.1 关系创建

**车站实体**

```sql
Drop table if exists Station;
create table Station (
	ID integer primary key,
	StationName varchar,
	Facility varchar,
	geom geometry(POINT,4326),
	UpFirstTime time,
	UpLastTime time,
	DownFirstTime time,
	DownLastTime time
);
```

**线路实体**

```sql
Drop table if exists Line;
create table Line(
	ID integer primary key,
	LineName varchar,
	geom geometry(MultiLineString, 4326)
);
```

**用户实体**

```sql
Drop table if exists Passenger;
create table Passenger(
	ID integer primary key;
	PassName varchar,
	Telephone varchar,
	Citizen_cardID varchar,
	Balance numeric
);
```

**乘车记录实体**

```sql
Drop table if exists Trip;
create table Trip(
	ID integer primary key,
	foreign key PassengerID references Passenger(ID),
	foreign key EnterStation references Station(ID),
	foreign key ExStation references Station(ID),
	Entertime timestamp,
	ExTime timestamp,
	cost numeric
);
```

**列车实体**

```sql
Drop table if exists Train;
create table Train(
	ID integer primary key,
	TrainType varchar,
	foreign key lineID references Line(ID),
	OutDate date 
);
```

**车站联系实体**

```sql
Drop table if exists Link;
create table Link(
	foreign key FromStation references Station(ID),
	foreign key ToStation references Station(ID),
	foreign key lineID references Line(ID),
	Distance numeric,
	TimeCost numeric
);
```

**列车到站实体**

```sql
Drop table if exists Arrive;
create table Arrive(
	ArriveTime timestamp,
	foreign key TrainID references Train(ID),
	foreign key StationID references Station(ID),
	Direction varchar
);
```

### 5.2 视图创建

#### 用户视图

**用户个人信息视图**

```sql
create view User_Info
as
select PassName,Telephone,Balance
from Passenger
where ID=123456
```

**用户线路查询视图**

```sql
create view user_station
as
select Station,Facility,geom
from station;

create view user_line
as
select LineName,geom
from Line;
```

**用户首末班车查询视图**

```sql
create view train_time
as
select UpFirstTime,UpLastTime,DownFirstTime,DownLastTime
from Station
where StationName='浙大紫金港';
```

#### 行车调度员视图

```sql
create view Crowd_Num
as
select count(*) from Trip
where Entertime>17:00 and Entertime<17:30;

create view Train_Info
as
select * from Arrive
where StationID=(select ID from Station where StationName='火车东站');
```

#### 客服中心工作人员视图

```sql
create view User_table
as
select * from Passenger;

create view Trip_table
as
select * from Trip;
```

### 5.3 索引创建

**示例：车站索引**

```sql
Drop index if exists Nameindex;
create index Nameindex on Station(StationName);
```

### 5.4 用户授权

**示例：将插入删除用户信息表权限赋予客服中心工作人员甲**

```sql
Grant insert,delete on Passenger
To '甲'
```

### 5.5 数据库应用

#### 线路查询

**最少站点查询**

```sql
select id gid,name,geom from(
with recursive X(node,count,path,cycle) as (
 select id,0,array[id],false from station where name='虾龙圩'
	union
 select tostation,count+1,path||tostation,tostation=any(path)
	from link,X
	where fromstation=X.node and not cycle and count<30
) 
select *from X where node=(select id from station where name='凤起路') order by count limit 1
)re,station
where id=any(path);
```

**最少换乘查询**

```sql
select id gid,name,geom from(
select path,lineid1,links,depth,count(*) from(
WITH recursive R(node,depth,path,lineid1,links,circle) as (
       select id, 0, array[id], array[]::integer[], array[]::integer[],false 
        from STATION where name = '火车东站'
     UNION
       select toStation,depth + 1,path || toStation,lineid1 || lineID,links||id,toStation = any(path) 
       from LINK, R 
       where fromStation = node and not circle and depth < 30
)
select depth,path,lineid1,links from R where node = (select id from STATION where name = '浙大紫金港') order by depth) re,line 
where line.id =any(lineid1) group by path,lineid1,links,depth order by count,depth limit 1) t,station where id=any(path);
```

**最少路程查询**

```sql
SELECT seq, node, edge, cost FROM pgr_Dijkstra(
  'select  id, fromstation as source, tostation as target, distance as cost from AIRPORT_LINK',
  (select id from station where name = '三坝'), 
    (select id from station where name = '凤起路'), true);
```

#### 车站设施查询

```sql
select facility from station where name='虾龙圩';
```

#### 首末班车查询

```sql
select UpFirstTime from station where name='虾龙圩';
select UpLastTime from station where name='虾龙圩';
select DownFirstTime from station where name='虾龙圩';
select DownLastTime from station where name='虾龙圩';
```

#### 列车到站时间查询

```sql
SELECT (ArriveTime-(select LOCALTIME)) time FROM Arrive
where stationID=(select id from station where name='三坝') 
and Direction=1 and time >0 order by time limit 2;
```

#### 用户乘车记录查询

```sql
select*from Trip WHERE id = 1000;
```

#### 用户信息插入、删除、查询

```sql
insert into Passenger (id,Name,Telephone,Citizen_cardID) values (1000,'test','16789067890','12346567');
DELETE FROM Passenger WHERE id = 1000;
select*from Passenger WHERE id = 1000;
```

## 六、附录

### 小组合作信息

钟璟文：总体架构、需求分析、逻辑设计、物理设计

李烨：PPT制作、数据库应用部分、ER图绘制、概念设计
