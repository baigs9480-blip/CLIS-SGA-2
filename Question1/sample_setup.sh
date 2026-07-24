#!/bin/bash

rm -rf submissions backup report.txt duplicates.txt errors.log
mkdir -p submissions

printf "Operating Systems Assignment - Student 101\n" > submissions/student_101.txt
cp submissions/student_101.txt submissions/student_102.txt
printf "Computer Networks Assignment - Student 103\n" > submissions/student_103.txt
printf "Database Assignment - Student 104\n" > submissions/student_104.txt
cp submissions/student_103.txt submissions/student_105.txt

echo "Five sample submission files were created."
