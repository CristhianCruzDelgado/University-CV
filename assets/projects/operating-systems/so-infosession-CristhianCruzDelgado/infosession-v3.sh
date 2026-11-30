#!/bin/bash

# Operating Systems
# Bash project
# Cristhian Adoney Cruz Delgado
# Version 3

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

# Disponibility() { }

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

Select_command() {
  if [[ "$Sessions_or_processes" == "sessions" ]]; then
    echo "   $TEXT_BLINK$TEXT_YELLOW Sessions table.$RESET"
    Command=$(ps -eo sid,pgid,pid,user,tty,%mem,cmd --no-header) 
    HEADER_PS="$TEXT_BOLD$TEXT_RED     SID  nPGID     %MEM     PID      USER    TTY    CMD$RESET"
    FORMAT_PS="%8s %7s %7s %7s %10s %6s %.200s\n"
  elif [[ "$Sessions_or_processes" == "processes" ]]; then
    echo "   $TEXT_BLINK$TEXT_YELLOW Processes table.$RESET"
    Command=$(ps -eo sid,pgid,pid,user,tty,%mem,cmd --no-header) 
    HEADER_PS="$TEXT_BOLD$TEXT_RED     SID    PGID     PID       USER    TTY    %MEM     CMD$RESET"
    FORMAT_PS="%8s %7s %7s %10s %6s %7s %.200s\n"
  else
    echo "   $TEXT_BLINK$TEXT_YELLOW Files table.$RESET"  
    Command=$(lsof +d "$directory")
  fi
}

Filter_process() {
  if [[ "$Open_files_DIR" == "false" ]]; then # processes ...
    if [[ "$Process_ID_ZERO" == "true" && "$Process_ID_USER" == "true" && "$Process_open_TERMINAL" == "true" ]]; then
      echo "   $TEXT_BLINK$TEXT_YELLOW Option -z, -u and -t.$RESET"
      Filter="awk '\$1 == 0' | grep -E ' ($users) ' | awk -v terminal=? '\$5 != terminal'"
    elif [[ "$Process_ID_ZERO" == "true" && "$Process_ID_USER" == "true" ]]; then
      echo "   $TEXT_BLINK$TEXT_YELLOW Option -z, -u.$RESET"
      Filter="awk '\$1 == 0' | grep -E ' ($users) '"
    elif [[ "$Process_ID_USER" == "true" && "$Process_open_TERMINAL" == "true" ]]; then
      echo "   $TEXT_BLINK$TEXT_YELLOW Option -u and -t.$RESET"
      Filter="awk -v terminal=? '\$1 != 0 && \$5 != terminal' | grep -E ' ($users) '"
    elif [[ "$Process_ID_ZERO" == "true" && "$Process_open_TERMINAL" == "true" ]]; then
      echo "   $TEXT_BLINK$TEXT_YELLOW Option -z and -t.$RESET"
      Filter="awk -v terminal=? '\$1 == 0 && \$5 != terminal'"
    elif [[ "$Process_ID_ZERO" == "true" ]]; then
      echo "   $TEXT_BLINK$TEXT_YELLOW Option -z.$RESET"
      Filter="awk '\$1 == 0'"
    elif [[ "$Process_ID_USER" == "true" ]]; then
      echo "   $TEXT_BLINK$TEXT_YELLOW Option -u.$RESET"
      Filter="awk '\$1 != 0' | grep -E ' ($users) '"
    elif [[ "$Process_open_TERMINAL" == "true" ]]; then
      echo "   $TEXT_BLINK$TEXT_YELLOW Option -t.$RESET"
      Filter="awk -v terminal=? '\$1 != 0 && \$5 != terminal'"
    else 
      echo "   $TEXT_BLINK$TEXT_YELLOW Default option.$RESET"
      Filter="awk '\$1 != 0'"
    fi
  elif [[ "$Open_files_DIR" == "true" ]]; then # archivos ...
    if [[ "$Process_ID_ZERO" == "true" && "$Process_ID_USER" == "true" && "$Process_open_TERMINAL" == "true" ]]; then
      echo "   $TEXT_BLINK$TEXT_YELLOW Option -z, -u, -t and -d.$RESET"
      Filter="awk '\$2 == 0' | grep -E ' ($users) ' | awk -v dir=\$directory '\$9 == dir'"
    elif [[ "$Process_ID_ZERO" == "true" && "$Process_ID_USER" == "true" ]]; then
      echo "   $TEXT_BLINK$TEXT_YELLOW Option -z and -u and -d.$RESET"
      Filter="awk '\$2 == 0' && grep -E ' ($users) '"
    elif [[ "$Process_ID_USER" == "true" && "$Process_open_TERMINAL" == "true" ]]; then
      echo "   $TEXT_BLINK$TEXT_YELLOW Option -u, -t and -d.$RESET"
      Filter="awk -v dir=\$directory '\$2 != 0 && \$9 == dir' | grep -E ' ($users) '"
    elif [[ "$Process_ID_ZERO" == "true" && "$Process_open_TERMINAL" == "true" ]]; then
      echo "   $TEXT_BLINK$TEXT_YELLOW Option -z, -t and -d.$RESET"
      Filter="awk -v dir=\$directory '\$2 == 0 && \$9 == dir'"
    elif [[ "$Process_ID_ZERO" == "true" ]]; then
      echo "   $TEXT_BLINK$TEXT_YELLOW Option -z and -d.$RESET"
      Filter="awk '\$2 == 0'"
    elif [[ "$Process_ID_USER" == "true" ]]; then
      echo "   $TEXT_BLINK$TEXT_YELLOW Option -u and -d.$RESET"
      Filter="awk '$2 != 0' && grep -E ' ($users) '"
    elif [[ "$Process_open_TERMINAL" == "true" ]]; then
      echo "   $TEXT_BLINK$TEXT_YELLOW Option -t and -d.$RESET"
      Filter="awk -v dir=\$directory '\$2 != 0' && \$9 == dir'"
    else 
      echo "   $TEXT_BLINK$TEXT_YELLOW Option -d.$RESET"
    fi
  fi
}

Select_output() { 
  if [[ "$Sessions_or_processes" == "sessions" && -n $2 ]]; then 
    Output=$(echo "$1" | eval "$2" | sort -k 1 )
  elif [[ "$Sessions_or_processes" == "processes" && -n $2 ]]; then 
    Output=$(echo "$1" | eval "$2" | sort -k 4 | awk -v header="$HEADER_PS" -v format="$FORMAT_PS" \
    'BEGIN{printf "%s\n", header} {printf format, $1, $2, $3, $4, $5, $6, $7}' )
  elif [[ "$Sessions_or_processes" == "" && -n $2 ]]; then 
    Output=$(echo "$1" | eval "$2" | sort -k 3 )
  fi
} 

Show_table() { 
  if [ -z "$Output" ]; then
    Error "No match was found."
  else
    echo
    if [[ "$Sessions_or_processes" == "sessions" ]]; then
      echo "$Output" | awk -v header="$HEADER_PS" -v format="$FORMAT_PS" \
      'BEGIN {printf "%s\n", header} {printf format, $1, $2, $6, $3, $4, $5, $7}'
    else
      echo "$Output"
    fi
    echo
  fi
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
      while [[ -n $1 && $1 != -* ]]; do
        users+="$1|"
        shift
      done
      users=${users%|}
      continue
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
      directory=/dev/pts
      ;;
    *)
      Error "No valid option was entered."
      ;;
  esac
  shift
done

Select_command

Filter_process 

Select_output "$Command" "$Filter"

Show_table "$Output"

exit 0

# 1. Session ID of each process (sid)
# 2. ID of the process group it belongs to (pgid)
# 3. Process ID (pid)
# 4. Effective user of the session leader process. (user)
# 5. ID of the controlling terminal, or ? if there is none (tty)
# 6. Percentage of memory used by the process (%mem)
# 7. Command that started the process (cmd)

# 1. Session ID of the whole group of processes (sid)
# 2. Total number of process groups in the session (pgid)
# 3. Total memory used by every process in the session (%mem)
# 4. ID of the session leader process (pid)
# 5. Effective user of the session leader process (user)
# 6. ID of the session leader's terminal (tty)
# 7. Command that started the session leader (cmd)