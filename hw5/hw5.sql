select carid,position,id as roadid from
(
    select time,position,userName,carID from track
    where (time,carID) in (select max(time),carID from track group by carID)
) as Current,edges
where ST_Distance(Current.position,edges.geom) in (
        select min(ST_Distance(Current.position,edges.geom)) from 
        (select time,position,userName,carID from track
        where (time,carID) in (select max(time),carID from track group by carID)) 
    as Current,edges group by position
)

CREATE TABLE Employee (
Name CHAR(15) PRIMARY KEY,
Deptid INTEGER,
Salary DECIMAL(10,2),
Job_Title CHAR(15));

CREATE TABLE Salarylog (
UserName CHAR(30) PRIMARY KEY,
EmpName CHAR(30),
OldSalary DECIMAL(10,2),
NewSalary DECIMAL(10,2));

Create Trigger RaiseTrig
After Update Of (Salary) On Employee -- 触发事件
Referencing OLD Row As OldRow, NEW Row As NewRow
For Each Row
When((NewRow.Salary - OldRow.Salary) /
OldRow.Salary > 0.1)
Insert Into SalaryLog
Values (USER, NewRow.Name, OldRow.Salary, NewRow.Salary);