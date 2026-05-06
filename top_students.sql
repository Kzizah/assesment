-- Database creation
 create database top_students;
-- use top_students
use top_students;
-- table creation
CREATE TABLE STUDENT (
    ID INT PRIMARY KEY,
    NAME VARCHAR(100) NOT NULL,
    SCORE FLOAT NOT NULL CHECK (SCORE >= 0)
);
-- describe table student
describe STUDENT;
-- Insert sample data
INSERT INTO STUDENT (ID, NAME, SCORE) VALUES
(1, 'Bob', 50.0),
(2, 'John', 65.5),
(3, 'Harry', 45.0),
(4, 'Dick', 85.0),
(5, 'Dev', 25.0),
(6, 'Sid', 98.0),
(7, 'Tom', 90.0),
(8, 'Julia', 70.5),
(9, 'Erica', 81.0),
(10, 'Jerry', 85.0);
-- test query
SELECT ID, NAME
FROM STUDENT
ORDER BY SCORE DESC, ID ASC
LIMIT 3;