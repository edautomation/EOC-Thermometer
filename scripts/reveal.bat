@echo off
set EXERCISE=%1

git fetch private
git push public refs/tags/%EXERCISE%:refs/heads/%EXERCISE%
echo ✅ %EXERCISE% is now live as a branch on the public repo!