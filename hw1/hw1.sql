--站点关系创建
drop table if exists station;
CREATE TABLE station (
    station_id smallint not null primary key,
    station_name text,
    lat real,
    long real,
    dock_count smallint,
    city text,
    installation_date date,
    zip_code text
);
--租车关系创建
drop table if exists Trip;
create table Trip(
    id int not null primary key,
    duration int,
    start_time timestamp,
    start_station_name text,
    start_station_id smallint,
    end_time timestamp,
    end_station_name text,
    end_station_id smallint,
    bike_id smallint,
    foreign key (start_station_id) references station(station_id),
    foreign key (end_station_id) references station(station_id)
);
--天气关系创建
drop table if exists weather;
CREATE TABLE weather (
    date date not null,--date
    max_temp real,
    mean_temp real,
    min_temp real,
    max_visibility_miles real,
    mean_visibility_miles real,
    min_visibility_miles real,
    max_wind_speed_mph real,
    mean_wind_speed_mph real,
    max_gust_speed_mph real,
    cloud_cover real,
    events text,
    wind_dir_degrees real,
    zip_code text not null,--zip_code
    primary key(date,zip_code)
);
--导入数据。路径不能有中文，还要注意权限问题
copy station from  'D:/station.txt' delimiter ',';
copy trip from  'D:/trip.txt' delimiter ',';
copy weather from  'D:/weather.txt' (delimiter ',' ,NULL '');
--租车与还车
/*
假设最近一次的租车发生在2015年8月31号的23点26分，站点50，车编号为288，还车时间为2015年8月31号的23点39分，站点70。构造两个SQL语句模拟用户租车和还车过程，租车时插入id, start_time, start_station_name, start_station_id, bike_id属性数据，id为trip数据库中id的最大值加1，还车时，使用租车记录id，更新end_time, end_station_name, end_station_id，duration属性数据。
*/
insert into Trip (id,start_time,start_station_name,start_station_id,bike_id)
values (
    (select max(id)+1 from Trip),
    '2015-8-31 23:26',
    (select station_name from Station where station_id=50),
    50,
    288);
update Trip
set
end_time='2015-8-31 23:39',
end_station_name=(select station_name from Station where station_id=70),
end_station_id=70,
duration=13
where bike_id=288;
--查询城市站点数量
/*
查询每个城市的站点数量。查询结果模式为(city, number)，按站点数目降序排列，站点数目相同时，按城市名升序排列。（2分）
空间关联：站点按所在城市进行关联
*/
select city,count(station_id) as number
from Station
group by city
order by count(station_id) desc,city asc;
--查询累计行驶时间
select s as END_TIME, sum(duration) as total
from(
select T.end_time as T,S.end_time as S, T.duration
from Trip as T,Trip as S
where T.end_time<=S.end_time and T.bike_id=697 and S.bike_id=697
group by S.end_time,T.end_time,T.duration
) as timetable
group by s
order by s
--查询每个站点当前自行车数量
/*找每个自行车在Trip里的最后一条记录，按照终点站group*/
select end_station_id as station_id, count(bikeid) as bike_count
from
(
    (
        --找每个自行车的最后一条记录
        select max(end_time) as endtime,bike_id as bikeid
        from Trip
        group by bike_id
    ) as S join Trip on Trip.end_time=S.endtime and Trip.bike_id=S.bikeid
) as T
group by end_station_id
order by bike_count desc,station_id
--查询最受欢迎站点
select H.city,H.station_name,H.visit_count from
(
    select *
    from(
        select station_name,sum(count) visit_count
        from (
                select station_name, count(station_name)
                from trip T join Station S on S.station_id = T.start_station_id
                group by station_name
            union all
                select station_name, count(station_name)
                from trip T join Station S on S.station_id = T.end_station_id
                group by station_name
            ) s1
            group by station_name
    ) A natural join Station B 
) H
where(
    select count(1) from 
    (
        select *
        from(
            select station_name,sum(count) visit_count
            from (
                    select station_name, count(station_name)
                    from trip T join Station S on S.station_id = T.start_station_id
                    group by station_name
            union all
                    select station_name, count(station_name)
                    from trip T join Station S on S.station_id = T.end_station_id
                    group by station_name
                ) s2
                group by station_name
        ) A natural join Station B 
    ) H2 
    where H.city = H2.city and H.visit_count <H2.visit_count
)<1
order by H.city,H.visit_count desc;
--查询非正常移动
select id as former_trip_id,lastendtime as former_end_time,end_station_name as former_end_station_name,latter_trip_id,firststartime as latter_start_time,latter_start_station_name
from 
(
Trip join
(
    select lastendtime,firststartime,id as latter_trip_id,start_station_name as latter_start_station_name from
    (
        (select end_time as lastendtime,min(start_time) as firststartime
        from(
                select T.end_time,S.start_time
                from Trip as T,Trip as S
                where T.end_time<=S.start_time and T.bike_id=697 and S.bike_id=697
            ) as timetable
        group by end_time) as mintime
        left join Trip on mintime.firststartime=Trip.start_time and Trip.bike_id=697
    ) as resultstart
) as s1 on s1.lastendtime=Trip.end_time and Trip.bike_id=697 and s1.latter_start_station_name<>Trip.end_station_name) as result


--分析气温与租车的关系
select month,avg(temp),count(id)/max(extract(day from start_time)) as number
from 
(
Trip join 
(
    select zip_code,station_id,month,temp from 
    (
        Station natural right join 
            (
                select zip_code,extract(month from date) as month,avg(mean_temp) as temp
                from weather
                where extract(year from date)=2014 and zip_code='94107'
                group by month,zip_code
            ) as s1
    ) as stationdata


) as s2 on Trip.start_station_id=s2.station_id and extract(month from Trip.start_time)=s2.month and extract(year from Trip.start_time)=2014) as s3
group by month

--查询不同天气下的租车数量
select events,count(id) from
(
    (
        select id,start_time as time1 ,zip_code from
        (Trip join station on Trip.start_station_id=station.station_id) as s0 --limit 200
    ) as s1
    join
    (
        select zip_code,date as time2,events
        from weather 
        order by date
    ) as s2
    on extract(year from s1.time1)=extract(year from s2.time2) and extract(month from s1.time1)=extract(month from s2.time2) and extract(day from s1.time1)=extract(day from s2.time2) and s1.zip_code=s2.zip_code
) as total
group by events


--附加题
select count(id)
from
(
    (select id as start_id,start_station_id from
    (Trip join Station on Trip.start_station_id=Station.station_id) as s where city='San Jose')
    join
    (select id as start_id,start_station_id from
    (Trip join Station on Trip.end_station_id=Station.station_id) as s where city='San Jose')
) as total
where total.city='San Jose'

select count(id)
from
(
    Trip join Station on (Trip.start_station_id=Station.station_id or Trip.end_station_id=Station.station_id) and Station.city='San Jose'
) as total

select H.city,H.station_name,H.visit_count from
(
    select *
    from(
        select station_name,sum(count) visit_count
        from (
                select station_name, count(station_name)
                from trip T join Station S on S.station_id = T.start_station_id
                group by station_name
            union all
                select station_name, count(station_name)
                from trip T join Station S on S.station_id = T.end_station_id
                group by station_name
            ) s1
            group by station_name
    ) A natural join Station B 
) H
where(
    select count(1) from 
    (
        select *
        from(
            select station_name,sum(count) visit_count
            from (
                    select station_name, count(station_name)
                    from trip T join Station S on S.station_id = T.start_station_id
                    group by station_name
            union all
                    select station_name, count(station_name)
                    from trip T join Station S on S.station_id = T.end_station_id
                    group by station_name
                ) s2
                group by station_name
        ) A natural join Station B 
    ) H2 
        where H.city = H2.city and H.visit_count <H2.visit_count
)<1
order by H.city,H.visit_count desc;