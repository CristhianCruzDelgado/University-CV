#!/bin/bash

# Operating Systems
# Bash project
# Cristhian Adoney Cruz Delgado
# Version 2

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
HEADER_PS="$TEXT_BOLD$TEXT_RED    SID   PGID   PID   USER     TTY  %MEM   CMD$RESET"
FORMAT_PS="%6s %6s %6s %6s %6s %6s %s\n"
# variables
Sessions_or_processes="sessions"
Process_ID_ZERO="false"
Process_ID_USER="false"
users=""
Open_files_DIR="false"
directory=""
Process_open_TERMINAL="false"

# functions
Error() {
  echo
  echo "    ${1:-" An error occurred during execution."}" 1>&2
  echo "   $TEXT_BLINK Try $0 -h$RESET"
  echo
  exit 1
}

Help() {
  echo
  echo "    This program solves the Bash project for Operating Systems.
    It shows$TEXT_BOLD information about the session.$RESET
    Script usage:
        infosession.sh [-h] [-e ] [-z] [-u user1...] [-d dir] [-t]
   $TEXT_BOLD -h$RESET 
        shows help on how to use the script
   $TEXT_BOLD -e$RESET 
        shows processes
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

Filter_process() {
  if [[ "$Open_files_DIR" == "false" ]]; then
    Filter=$(awk '$1 != 0')
    if [[ "$Process_ID_ZERO" == "true" && "$Process_ID_USER" == "true" && "$Process_open_TERMINAL" == "true" ]]; then
      echo "   $TEXT_BLINK$TEXT_YELLOW Option -z, -u and -t.$RESET"
      Filter=$(awk -v teminal=? '$ $1 == 0 && 5 != terminal')
    elif [[ "$Process_ID_ZERO" == "true" && "$Process_ID_USER" == "true" ]]; then
      echo "   $TEXT_BLINK$TEXT_YELLOW Option -z, -u.$RESET"
      Filter=$(awk '$1 == 0')
    elif [[ "$Process_ID_USER" == "true" && "$Process_open_TERMINAL" == "true" ]]; then
      echo "   $TEXT_BLINK$TEXT_YELLOW Option -u and -t.$RESET"
      Filter=$(awk -v teminal=? ' $1 != 0 && $5 != terminal')
    elif [[ "$Process_ID_ZERO" == "true" && "$Process_open_TERMINAL" == "true" ]]; then
      echo "    $TEXT_BLINK$TEXT_YELLOW Option -z and -t.$RESET"
      Filter=$(awk -v teminal=? ' $1 == 0 && $5 != terminal')
    elif [[ "$Process_ID_ZERO" == "true" ]]; then
      echo "    $TEXT_BLINK$TEXT_YELLOW Option -z.$RESET"
      Filter=$(awk '$1 == 0')
    elif [[ "$Process_ID_USER" == "true" ]]; then
      echo "   $TEXT_BLINK$TEXT_YELLOW Option -u.$RESET"
    elif [[ "$Process_open_TERMINAL" == "true" ]]; then
      echo "   $TEXT_BLINK$TEXT_YELLOW Option -t.$RESET"
      Filter=$(awk -v teminal=? '$1 != 0 && $5 != terminal')
    fi
  elif [[ "$Open_files_DIR" == "true" ]]; then
    if [[ "$Process_ID_ZERO" == "true" && "$Process_ID_USER" == "true" && "$Process_open_TERMINAL" == "true" ]]; then
      echo "   $TEXT_BLINK$TEXT_YELLOW Option -z, -u, -t and -d.$RESET"
      Filter=$(awk -v user="$user" -v teminal=/dev/pts '$9 == terminal && $1 == 0 && $3 == user')
    elif [[ "$Process_ID_ZERO" == "true" && "$Process_ID_USER" == "true" ]]; then
      echo "   $TEXT_BLINK$TEXT_YELLOW Option -z and -u and -d.$RESET"
      Filter=$(awk -v user="$user" '$1 == 0 && $3 == user')
    elif [[ "$Process_ID_USER" == "true" && "$Process_open_TERMINAL" == "true" ]]; then
      echo "   $TEXT_BLINK$TEXT_YELLOW Option -u, -t and -d.$RESET"
      Filter=$(awk -v user="$user" -v teminal=/dev/pts '$9 == terminal && $1 != 0 && $3 == user')
    elif [[ "$Process_ID_ZERO" == "true" && "$Process_open_TERMINAL" == "true" ]]; then
      echo "    $TEXT_BLINK$TEXT_YELLOW Option -z, -t and -d.$RESET"
      Filter=$(awk -v teminal=/dev/pts '$9 == terminal && $1 == 0')
    elif [[ "$Process_ID_ZERO" == "true" ]]; then
      echo "    $TEXT_BLINK$TEXT_YELLOW Option -z and -d.$RESET"
      Filter=$(awk '$1 == 0')
    elif [[ "$Process_ID_USER" == "true" ]]; then
      echo "   $TEXT_BLINK$TEXT_YELLOW Option -u and -d.$RESET"
      Filter=$(awk -v user="$user" '$1 != 0 && $3 == user')
    elif [[ "$Process_open_TERMINAL" == "true" ]]; then
      echo "   $TEXT_BLINK$TEXT_YELLOW Option -t and -d.$RESET"
      Filter=$(awk -v teminal=/dev/pts '$1 != 0 && $9 == terminal')
    fi
  fi
}

Show_process() {
  echo 
    # comando ps
  if [[ "$Open_files_DIR" == "false" ]]; then
    echo "$1" | "$2" | awk -v header="$HEADER_PS" -v format="$FORMAT_PS" 'BEGIN{printf "%s\n", header} {printf format, $1, $2, $3, $4, $5, $6, $7}' | sort -k 3
    # comando lsof
  elif [[ "$Open_files_DIR" == "true" ]]; then
    echo "$1" | "$2" | sort -k 4
  fi
  echo
}

# script

Show_time

# read the arguments, while there is an argument
while [[ -n $1 ]]; do 
  case $1 in 
    -h) 
      Help
      ;;
    -e)
      Sessions_or_processes="processes"
      ;;
    -z)
      Process_ID_ZERO="true"
      ;;
    -u)
      shift
      if [[ -z $1 || $1 == -* ]]; then
          Error "No user name was given for the -u option."
      fi
      Process_ID_USER="true"
      users="$1"
      ;;
    -d)
      shift
      if [[ -z $1 || $1 == -* ]]; then
          Error "No directory name was given for the -d option."
      fi 
      Sessions_or_processes=""
      Open_files_DIR="true"
      directory=$1
      ;;
    -t)
      Process_open_TERMINAL="true"
      directory="/dev/pts"
      ;;
    *)
      Error "No valid option was entered."
      ;;
  esac
  shift
done

if [[ "$Sessions_or_processes" == "sessions" ]]; then
  echo "   $TEXT_BLINK$TEXT_YELLOW Sessions table.$RESET"
  if [[ "$Process_ID_USER" == "false" ]]; then
    Command=$(ps -o sid,pgid,pid,user,tty,%mem,cmd --no-header) 
  elif [[ "$Process_ID_USER" == "true" ]]; then
    Command=$(ps -o sid,pgid,pid,user,tty,%mem,cmd --no-header -u "$users")
  fi
elif [[ "$Sessions_or_processes" == "processes" ]]; then
  echo "    $TEXT_BLINK$TEXT_YELLOW Processes table.$RESET"
  if [[ "$Process_ID_USER" == "false" ]]; then
    Command=$(ps -eo sid,pgid,pid,user,tty,%mem,cmd --no-header) 
  elif [[ "$Process_ID_USER" == "false" ]]; then
    Command=$(ps -o sid,pgid,pid,user,tty,%mem,cmd --no-header -u "$users")
  fi
else
  echo "    $TEXT_BLINK$TEXT_YELLOW Files table.$RESET"  
  Command=$(lsof +d "$directory")
fi

Filter_process 

Show_process "$Command" "$Filtrer"

exit 0