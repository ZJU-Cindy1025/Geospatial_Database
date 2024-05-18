
select gid,full_name as name,geom
from ushighways
where gid=(
select gid
from
(
    select ushighways.gid,count(usaccidents.gid) as accicount
    from ushighways,usaccidents
    where
    ST_DWithin(ushighways.geom::geography,usaccidents.geom::geography,500) and (usaccidents.month=8 or usaccidents.month=9)
    group by ushighways.gid
) as accitable
order by accicount desc
limit 1
)

select * from usaccidents limit 10

select hour1 as hour,round(avg_weekday_count::numeric,4) as avg_weekday_count,round(avg_weekend_count::numeric,4) as avg_weekend_count from
(
    (select hour as hour1,count(*)::float /
                            (select count(*) as daycount from(
                            select month,day,year
                            from usaccidents
                            where day_week>=2 and day_week<=6 and drunk_dr>0
                            group by month,day,year
                            ) as daytable)::float as avg_weekday_count
        from usaccidents where day_week>=2 and day_week<=6 and drunk_dr>0 group by hour
    ) T1
join
    (select hour as hour2,count(*)::float /
                            (select count(*) as daycount from(
                            select month,day,year
                            from usaccidents
                            where (day_week<2 or day_week>6) and drunk_dr>0
                            group by month,day,year
                            ) as daytable)::float as avg_weekend_count
        from usaccidents where (day_week<2 or day_week>6) and drunk_dr>0 group by hour
    ) T2
on T1.hour1=T2.hour2
) as T
where hour1<=23
order by hour1

select total_num,dr_num,hour1,round(dr_num::numeric/total_num::numeric,4) as percentage
from
(
    (select hour as hour1,count(*) as dr_num from usaccidents
    where drunk_dr>0
    group by hour) T1
    join
    (select hour as hour2,count(*) as total_num from usaccidents
    group by hour) T2
    on T1.hour1=T2.hour2
) as T
where hour1<=24
order by hour1

select h1 as hour,round(ratio1::numeric,4) as avg_weekday_ratio,round(ratio2::numeric,4) as avg_weekend_ratio
from (
    (select hour1 as h1,t::numeric/c::numeric as ratio1 from(
        (select hour as hour1,count(*) as c from usaccidents
        where day_week>=2 and day_week<=6 and hour<=24
        group by hour) T1
        join
        (select hour as hour2,count(*) as t from usaccidents
        where day_week>=2 and day_week<=6 and drunk_dr>0 and hour<=24
        group by hour) T2
        on T1.hour1=T2.hour2
    ) as TT1) as TTT1
    join
    (select hour1 as h2,t::numeric/c::numeric as ratio2 from(
        (select hour as hour1,count(*) as c from usaccidents
        where (day_week<2 or day_week>6) and hour<=24
        group by hour) T3
        join
        (select hour as hour2,count(*) as t from usaccidents
        where (day_week<2 or day_week>6) and drunk_dr>0 and hour<=24
        group by hour) T4
        on T3.hour1=T4.hour2
    ) as TT2) as TTT2
    on TTT1.h1=TTT2.h2
) as TT

select ushighways.gid as gid,ushighways.full_name as name,ushighways.geom,count(*) as value
from usaccidents,ushighways
where ST_DWithin(ushighways.geom::geography,usaccidents.geom::geography,500) and (usaccidents.day_week>=2 and usaccidents.day_week<=6) and drunk_dr>0
group by ushighways.gid,ushighways.full_name,ushighways.geom

select weather1 as weather,round(c1::numeric/c2::numeric,4) from (
    (select weather as weather1,count(*) as c1 from usaccidents
    where drunk_dr>0
    group by weather) T1
    join
    (select weather as weather2,count(*) as c2 from usaccidents
    group by weather) T2
    on T1.weather1=T2.weather2
) as T
where weather1<=30
order by weather

update uslakes set shape_area = ST_Area(geom::geography) where gid in 
(select gid from uslakes where abs(ST_Area(geom::geography) - shape_area) >= 1e-4);

select round(
(
    (select count(*) from usaccidents where day_week>=2 and day_week<=6 and drunk_dr>0)::float/
    (select count(*) from(
    select month,day,year
    from usaccidents
    where day_week>=2 and day_week<=6 and drunk_dr>0
    group by month,day,year
    ) as daytable)::float
)::numeric,4) as avg_weekday_count,
round((
    (select count(*) from usaccidents where (day_week<2 or day_week>6) and drunk_dr>0)::float/
    (select count(*) from(
    select month,day,year
    from usaccidents
    where day_week<2 or day_week>6 and drunk_dr>0
    group by month,day,year
    ) as daytable)::float
)::numeric,4)as avg_weekend_count