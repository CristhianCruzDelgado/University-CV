/* lexer written in Jison for the Dragon Book language */
/* translation of the by hand lexer in files lexer.js and tokens.js */

%{
// Keywords mapping
const keywords = new Map([
    ['if', 'IF'],
    ['else', 'ELSE'], 
    ['while', 'WHILE'],
    ['do', 'DO'],
    ['break', 'BREAK'],
    ['true', 'TRUE'],
    ['false', 'FALSE'],
    ['int', 'INT'],
    ['float', 'FLOAT'],
    ['char', 'CHAR'],
    ['bool', 'BOOL'],
    /* fill here */
]);
%}

%%

/* skips */
\s+                         { /* whitespaces */      }
\/\/[^\n]*                  { /* line commnets */    }
\/\*[\s\S]*\*\/             { /* multiline */        }

/* before ID */
"if"                        { return 'IF';           }
"else"                      { return 'ELSE';         }
"while"                     { return 'WHILE';        }
"do"                        { return 'DO';           }
"break"                     { return 'BREAK';        }
"true"                      { return 'TRUE';         }
"false"                     { return 'FALSE';        }
"int"                       { return 'INT';          }
"float"                     { return 'FLOAT';        }
"char"                      { return 'CHAR';         }
"bool"                      { return 'BOOL';         }
"print"                     { return 'PRINT';        }

[a-zA-Z_][a-zA-Z0-9_]*      { return 'ID';           }

/* before NUM */
[0-9]+\.[0-9]+              { return 'NUM_DEC';      }

[0-9]+                      { return 'NUM';          }

/* strings */
\'[^\']*\'                  { return 'STR';          }
\"[^\"]*\"                  { return 'STR';          }

/* logic operators */
"=="                        { return 'EQ';           }
"!="                        { return 'NE';           }
"<="                        { return 'LE';           }
">="                        { return 'GE';           }
"<"                         { return 'LT';           }
">"                         { return 'GT';           }
"||"                        { return 'OR';           }
"&&"                        { return 'AND';          }
"!"                         { return 'NOT';          }

/* arithmetic operators */
"+"                         { return '+';            }
"-"                         { return '-';            }
"*"                         { return '*';            }
"/"                         { return '/';            }

/* punctuation */
"="                         { return '=';            }
";"                         { return ';';            }
","                         { return ',';            }
"("                         { return '(';            }
")"                         { return ')';            }
"{"                         { return '{';            }
"}"                         { return '}';            }
"["                         { return '[';            }
"]"                         { return ']';            }

/* End of file */
<<EOF>>                     { return 'EOF';          }

/* Any other character */
.                           { 
                              const loc = (yylloc?.first_line) ? ` at line ${yylloc.first_line}, column ${yylloc.first_column}` : '';
                              throw new Error('Illegal character: ' + yytext + loc); 
                            }

%%
