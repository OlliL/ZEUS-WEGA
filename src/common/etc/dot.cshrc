# .cshrc
#  Csh startup command file for zeus super user .....
#	features:
#	-	sets path to find most admin type commands (/etc esp.)
#	-	sets history list for easy command correction
#	-	sets mail
#	-	sets prompt to identify user as super and should be careful
#			not to destroy anything
#	-	sets up convenient, commonly used alias's
#

# Set path for csh and sh
set path=(. /bin /usr/bin /etc /z/bin)
setenv PATH ":/bin:/usr/bin:/etc:/z/bin:"

# Set want shell variables
set prompt = "#\! "
@WEGA@set mail=/usr/spool/mail/wega
@ZEUS@set mail=/usr/spool/mail/zeus
set history = 18

# Setup the aliases
alias gt 'set gt=`/bin/pwd`;cd \!^'
alias gb 'set gb=`/bin/pwd`;cd $gt;set gt=$gb'
alias H history
@WEGA@alias ll ls -lisa
sync

