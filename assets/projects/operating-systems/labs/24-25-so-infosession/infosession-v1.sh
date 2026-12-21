#!/bin/bash

# Operating Systems
# Bash project
# Cristhian Adoney Cruz Delgado
# Version 1

# styles:
TEXT_BLINK=$(tput blink) # blink
TEXT_BOLD=$(tput bold) # bold
TEXT_RED=$(tput setaf 1) # red
TEXT_GREEN=$(tput setaf 2) # green
TEXT_YELLOW=$(tput setaf 3) # yellow
TEXT_BLUE=$(tput setaf 4) # blue
RESET=$(tput sgr0) # end of style

# constants
DATE=$(date +"%x %r%Z")
PS=$(ps -eo sid,pgid,pid,user,tty,%mem,cmd --no-header)
FORMAT="%6s %6s %6s %6s %6s %6s %s\n"
HEADER_PS="$TEXT_BOLD$TEXT_RED    SID   PGID   PID   USER     TTY  %MEM   CMD$RESET"
HEADER_LSOF="$TEXT_BOLD$TEXT_RED COMMAND   PID   USER   FD      TYPE DEVICE SIZE/OFF NODE  NAME$RESET"
SORT_PS=4 # user
SORT_LSOF=3 # user
# variables
Process_ID_BASH="false"
Process_ID_ZERO="false"
Process_ID_USER="false"
user=""
Open_files_DIR="false"
directory=""
Open_files_TERMINAL="false"

# functions
Error() {
  echo
  echo "    An error occurred during execution."
  echo "   $TEXT_BLINK Try $0 -h$RESET"
  echo
  exit 1
}

Help() {
  echo
  echo "    This program solves the Bash project for Operating Systems.
    It shows$TEXT_BOLD information about the session.$RESET
    Script usage:
   $TEXT_BOLD -h$RESET 
        shows help on how to use the script
   $TEXT_BOLD -z$RESET 
        shows processes whose session ID is 0
   $TEXT_BOLD -u$RESET USER ...
        shows processes of the given users
   $TEXT_BOLD -d$RESET DIRECTORY
        shows processes with files open in the given directory
   $TEXT_BOLD -t$RESET  
        shows processes with an associated terminal"
  echo
  exit 0
}

Show_time() {
  echo
  echo "   $TEXT_GREEN Date: $DATE"
  echo "    Refreshed by: $USER$RESET"
  echo
}

Filtrer_process() {
  if [[ "$Process_ID_ZERO" == "true" && "$Process_ID_USER" == "true" ]]; then
    echo "   $TEXT_BLINK$TEXT_YELLOW Option -z and -u.$RESET"
    echo
    echo "$HEADER_PS"
    echo "$PS" | awk -v user="$user" -v format="$FORMAT" '$4 == user {printf format, $1, $2, $3, $4, $5, $6, $7}' | sort -k "$SORT_PS"
    echo
  elif [[ "$Process_ID_USER" == "true" && "$Open_files_DIR" == "true" ]]; then
    echo "   $TEXT_BLINK$TEXT_YELLOW Option -u and -d.$RESET"
    echo
    echo "$HEADER_LSOF"
    lsof +d "$directory" -u "$user" 2>/dev/null | tail -n +2 | sort -k "$SORT_LSOF"
    echo
  elif [[ "$Process_ID_USER" == "true" && "$Open_files_TERMINAL" == "true" ]]; then
    echo "   $TEXT_BLINK$TEXT_YELLOW Option -u and -t.$RESET"
    echo
    echo "$HEADER_LSOF"
    lsof +d /dev/pts -u "$user" 2>/dev/null | tail -n +2 | sort -k "$SORT_LSOF"
    echo
  elif [[ "$Process_ID_BASH" == "true" ]]; then
    echo "   $TEXT_BLINK$TEXT_YELLOW Default option.$RESET"
    echo
    echo "$HEADER_PS"
    echo "$PS" | awk -v format="$FORMAT" '$1 != 0 {printf format, $1, $2, $3, $4, $5, $6, $7}' | sort -k "$SORT_PS"
    echo
  elif [[ "$Process_ID_ZERO" == "true" ]]; then
    echo "    $TEXT_BLINK$TEXT_YELLOW Option -z.$RESET"
    echo
    echo "$HEADER_PS"
    echo "$PS" | awk -v format="$FORMAT" '$1 == 0 {printf format, $1, $2, $3, $4, $5, $6, $7}' | sort -k "$SORT_PS"
    echo
  elif [[ "$Process_ID_USER" == "true" ]]; then
    echo "   $TEXT_BLINK$TEXT_YELLOW Option -u.$RESET"
    echo
    echo "$HEADER_PS"
    echo "$PS" | awk -v user="$user" -v format="$FORMAT" '$1 != 0 && $4 == user {printf format, $1, $2, $3, $4, $5, $6, $7}' | sort -k "$SORT_PS"
    echo
  elif [[ "$Open_files_DIR" == "true" ]]; then
    echo "   $TEXT_BLINK$TEXT_YELLOW Option -d.$RESET"
    echo
    echo "$HEADER_LSOF"
    lsof +d "$directory" 2>/dev/null | tail -n +2 | sort -k "$SORT_LSOF"
    echo
  elif [[ "$Open_files_TERMINAL" == "true" ]]; then
    echo "   $TEXT_BLINK$TEXT_YELLOW Option -t.$RESET"
    echo
    echo "$HEADER_LSOF"
    lsof +d /dev/pts 2>/dev/null | tail -n +2 | sort -k "$SORT_LSOF"
    echo
  fi
}

# script

Show_time

# shows the ps command
if [[ $# -eq 0 ]]; then 
  Process_ID_BASH="true"
# read the arguments, while there is an argument
else
  while [[ -n $1 ]]; do 
    case $1 in 
      -h) 
        Help
        ;;
      -z)
        Process_ID_ZERO="true"
        ;;
      -u)
        if [[ -z $2 || $2 == -* ]]; then
            Error
        fi
        Process_ID_USER="true"
        user=$2
        shift
        ;;
      -d)
        if [[ -z $2 || $2 == -* ]]; then
            Error
        fi 
        Open_files_DIR="true"
        directory=$2
        shift
        ;;
      -t)
        Open_files_TERMINAL="true"
        ;;
      *)
        Error
        ;;
    esac
    shift
  done
fi

Filtrer_process