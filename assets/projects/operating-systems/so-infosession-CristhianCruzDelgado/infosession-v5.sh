#!/bin/bash

# Operating Systems
# Bash project
# Cristhian Adoney Cruz Delgado
# Version 5

# styles
TEXT_BLINK=$(tput blink) # blink
TEXT_BOLD=$(tput bold) # bold
TEXT_RED=$(tput setaf 1) # red
TEXT_GREEN=$(tput setaf 2) # green
TEXT_YELLOW=$(tput setaf 3) # yellow
TEXT_BLUE=$(tput setaf 4) # blue
RESET=$(tput sgr0) # end of style

# variables
arg="false"
sessions_or_processes="sessions"
process_ID_ZERO="false"
process_ID_USER="false"
users=""
process_open_DIR="false"
process_open_TERMINAL="false"
sort_by="user"
sort_reverse="false"

# constants
COMMAND=$(ps -eo sid,pgid,pid,user,tty,%mem,cmd --no-header --sort=sid) 
USER="$USER"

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
        infosession.sh [-h] [-e ] [-z] [-u user1 ... ] [ -d dir ] [-t ] [-sm] [-r]
        infosession.sh [-h] [-z] [-u user1 ... ] [ -d dir ] [-t ] [-sg] [-r]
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
        shows processes with an associated terminal
   $TEXT_BOLD -sm$RESET 
        sorts the table by percentage of memory used
   $TEXT_BOLD -sg$RESET 
        sorts the table by the number of process groups in each session
   $TEXT_BOLD -r$RESET 
        sorts in reverse order"
  echo
  exit 0
}

Filter_process() { 
  option="Default option"
  filter="awk -v user=\$USER '\$1 != 0 && \$4 == user'"
  if [[ "$arg" == "true" ]]; then
    option="Option"
    filter="cat"
  fi
  if [[ "$process_ID_ZERO" == "true" ]]; then
    option+=" -z"
  elif [[ "$process_ID_ZERO" == "false" ]]; then
    filter+=" | awk '\$1 != 0'"
  fi
  if [[ "$process_ID_USER" == "true" ]]; then
    option+=" -u"
    filter+=" | grep -E ' ($users) '"
  fi
  if [[ "$process_open_DIR" == "true" ]]; then
    option+=" -d"
    COMMAND=$(ps -o sid,pgid,pid,user,tty,%mem,cmd --no-header -p $PIDS_LSOF)
  fi
  if [[ "$process_open_TERMINAL" == "true" ]]; then
    option+=" -t"
    filter+=" | awk -v terminal=? '\$5 != terminal'"
  fi
  echo "   $TEXT_BLINK$TEXT_YELLOW $option.$RESET"
}

Sort_process() {
  if [[ "$sort_by" == "user" ]]; then
    echo "   $TEXT_YELLOW Sorted by user.$RESET"
    order="sort -k 4 -b"
  elif [[ "$sort_by" == "memory" ]]; then
    echo "   $TEXT_YELLOW Sorted by memory used.$RESET"
    order="sort -k 6 -n"
  elif [[ "$sort_by" == "ngroups" ]]; then
    echo "   $TEXT_YELLOW Sorted by number of groups.$RESET"
    order="sort -k 2 -n"
  fi
  if [[ "$sort_reverse" == "true" ]]; then
    order+=" -r"
  fi 
}

Select_output() { 
  output=$(echo "$COMMAND" | eval "$filter")
  if [[ "$sessions_or_processes" == "sessions" ]]; then 
    echo "   $TEXT_YELLOW Sessions table.$RESET"   
    HEADER="$TEXT_BOLD$TEXT_RED     SID nPGID    %MEM     PID       USER   TTY    CMD$RESET"
    FORMAT="%8s %6s %7.1f %7s %10s %5s %.200s\n"
  elif [[ "$sessions_or_processes" == "processes" ]]; then 
    echo "   $TEXT_YELLOW Processes table.$RESET"
    HEADER="$TEXT_BOLD$TEXT_RED     SID    PGID     PID       USER    TTY    %MEM     CMD$RESET"
    FORMAT="%8s %7s %7s %10s %6s %7.1f %.200s\n"
  fi
}   

Sessions_process() {
  output=$(echo "$output" | LC_ALL=C awk \
  '{
    csid = $1
    cpgid = $2
    cpid = $3
    cmem = $6 

    if (csid != lsid) {
      if (NR > 1) {
        if (leader == 1) {
          print csid, npgid, cpid, cuser, ctty, smem, ccmd
        } else {
          print csid, npgid, "?", "?", "?", smem, "?"
        }
      }
      leader = 0
      lsid = csid
      npgid = 0
      smem = 0
    } 

    if (cpgid != lpgid) {
      lpgid = cpgid
      npgid++
    }

    smem += cmem 

    if (csid == cpid) {
      leader = 1
      cpid = $3
      cuser = $4
      ctty = $5
      ccmd = $7
    }
  } 
  END {
    if (leader == 1) {
      print csid, npgid, cpid, cuser, ctty, smem, ccmd       
    } else {
      print csid, npgid, "?", "?", "?", smem, "?"        
    }
  }')
}

Show_table() { 
  if [ -z "$output" ]; then
    Error "No match was found."
  else    
    if [[ "$sessions_or_processes" == "sessions" ]]; then
      echo "$output" | eval "$order" | LC_ALL=C awk -v header="$HEADER" -v format="$FORMAT" \
      'BEGIN {printf "%s\n", header} 
      {printf format, $1, $2, $6, $3, $4, $5, $7}'
    elif [[ "$sessions_or_processes" == "processes" ]]; then
      echo "$output" | eval "$order" | LC_ALL=C awk -v header="$HEADER" -v format="$FORMAT" \
      'BEGIN{printf "%s\n", header} 
      {printf format, $1, $2, $3, $4, $5, $6, $7}' 
    fi
  fi
}

# script

# read the arguments, while there is an argument
while [[ -n $1 ]]; do 
  case $1 in 
    -h) 
      Help
      ;;
    -z)
      arg="true"
      process_ID_ZERO="true"
      ;;
    -u)
      shift
      if [[ -z $1 || $1 == -* ]]; then
        Error "No user name was given for the -u option."
      fi
      arg="true"
      process_ID_USER="true"
      users=$1
      shift
      while [[ -n $1 && $1 != -* ]]; do
        users+="|$1"
        shift
      done
      continue
      ;;
    -d)
      shift
      if [[ -z $1 || $1 == -* ]]; then
        Error "No directory name was given for the -d option."
      fi 
      arg="true"
      process_open_DIR="true"
      PIDS_LSOF=$(lsof +d "$1" | tail -n +2 | awk '{print $2}')
      ;;
    -t)
      arg="true"
      process_open_TERMINAL="true"
      ;;
    -e)
      sessions_or_processes="processes"
      if [[ "$Sort_by" == "ngroups" ]]; then
        Error "This option is not compatible with the -sg option."
      fi
      ;;
    -sm)
      sort_by="memory"
      if [[ "$sort_by" == "ngroups" ]]; then
        Error "This option is not compatible with the -sg option."
      fi
      ;;
    -sg)
      sort_by="ngroups"
      if [[ "$sessions_or_processes" == "processes" ]]; then
        Error "This option is not compatible with the -sg option."
      fi
      if [[ "$sort_by" == "memory" ]]; then
        Error "This option is not compatible with the -sm option."
      fi
      ;;
    -r)
      sort_reverse="true"
      ;;
    *)
      Error "No valid option was entered."
      ;;
  esac
  shift
done

echo

Filter_process 

Sort_process

Select_output

if [[ "$sessions_or_processes" == "sessions" ]]; then
  Sessions_process
fi 

Show_table 

echo

exit 0