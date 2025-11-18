import sys
import os
import re
from enum import Enum, auto

# --- Enums for Token and Keyword Types ---

class TokenType(Enum):
    """
    Enum for the 9 possible token types.
    """
    KEYWORD = auto()
    SYMBOL = auto()
    IDENTIFIER = auto()
    INT_CONST = auto()
    STRING_CONST = auto()

class Keyword(Enum):
    """
    Enum for the 21 possible Jack keywords.
    """
    CLASS = auto()
    METHOD = auto()
    FUNCTION = auto()
    CONSTRUCTOR = auto()
    INT = auto()
    BOOLEAN = auto()
    CHAR = auto()
    VOID = auto()
    VAR = auto()
    STATIC = auto()
    FIELD = auto()
    LET = auto()
    DO = auto()
    IF = auto()
    ELSE = auto()
    WHILE = auto()
    RETURN = auto()
    TRUE = auto()
    FALSE = auto()
    NULL = auto()
    THIS = auto()

# --- Tokenizer Class ---

class JackTokenizer:
    """
    The JackTokenizer class.
    
    Reads a .jack input file, skips all comments and white space,
    and provides an interface for accessing its tokens one by one.
    """

    _KEYWORDS = {
        "class": Keyword.CLASS, "constructor": Keyword.CONSTRUCTOR,
        "function": Keyword.FUNCTION, "method": Keyword.METHOD,
        "field": Keyword.FIELD, "static": Keyword.STATIC, "var": Keyword.VAR,
        "int": Keyword.INT, "char": Keyword.CHAR, "boolean": Keyword.BOOLEAN,
        "void": Keyword.VOID, "true": Keyword.TRUE, "false": Keyword.FALSE,
        "null": Keyword.NULL, "this": Keyword.THIS, "let": Keyword.LET,
        "do": Keyword.DO, "if": Keyword.IF, "else": Keyword.ELSE,
        "while": Keyword.WHILE, "return": Keyword.RETURN
    }

    _SYMBOLS = {
        '{', '}', '(', ')', '[', ']', '.', ',', ';', '+', '-',
        '*', '/', '&', '|', '<', '>', '=', '~'
    }

    _XML_ESCAPE = {
        '<': '&lt;',
        '>': '&gt;',
        '"': '&quot;',
        '&': '&amp;'
    }

    def _init_(self, input_file_path: str):
        """
        Opens the input file and prepares to tokenize it.
        """
        try:
            self.file = open(input_file_path, 'r')
        except FileNotFoundError:
            raise Exception(f"Error: Could not open file {input_file_path}")
        
        self.current_line = ""
        self.current_token = None
        self.current_token_type = None
        self._current_keyword = None

        # A flag to track if we are inside a multi-line block comment
        self._in_block_comment = False

    def close(self):
        """Closes the input file stream."""
        if self.file:
            self.file.close()

    def _skip_whitespace_and_comments(self):
        """
        Internal method to skip all whitespace and comments.
        It updates self.current_line until it starts with a valid token
        or the file ends.
        """
        while True:
            # 1. If current line is empty, get a new one
            if not self.current_line.strip():
                if self._in_block_comment:
                    # We are in a block comment, keep reading lines
                    line = self.file.readline()
                    if not line:
                        raise Exception("Error: Unterminated block comment.")
                    
                    end_comment_index = line.find("*/")
                    if end_comment_index != -1:
                        # Found end of block comment
                        self.current_line = line[end_comment_index + 2:]
                        self._in_block_comment = False
                    else:
                        # Still in block comment, line is irrelevant
                        self.current_line = ""
                        continue
                
                else:
                    # Not in a block comment, just read the next line
                    line = self.file.readline()
                    if not line:
                        # End of file
                        self.current_line = ""
                        return
                    self.current_line = line
            
            # 2. We have a line, strip leading whitespace
            self.current_line = self.current_line.lstrip()

            # 3. Check for line comments
            if self.current_line.startswith("//"):
                self.current_line = ""
                continue
            
            # 4. Check for block comments
            if self.current_line.startswith("/*"):
                end_comment_index = self.current_line.find("*/")
                if end_comment_index != -1:
                    # Single-line block comment, e.g., /* comment */ token
                    self.current_line = self.current_line[end_comment_index + 2:]
                else:
                    # Start of a multi-line block comment
                    self._in_block_comment = True
                    self.current_line = ""
                continue
            
            # 5. If we are here, the line is not empty and not a comment
            if self.current_line.strip():
                break
            else:
                self.current_line = ""

    def hasMoreTokens(self) -> bool:
        """
        Checks if there are more tokens in the input.
        @return: True if there are more tokens, False otherwise.
        """
        self._skip_whitespace_and_comments()
        return bool(self.current_line.strip())

    def advance(self):
        """
        Gets the next token from the input and makes it the current token.
        This method should only be called if hasMoreTokens() is true.
        """
        if not self.hasMoreTokens():
            raise Exception("Error: 'advance' called with no more tokens.")
        
        self.current_line = self.current_line.lstrip()
        first_char = self.current_line[0]

        # Case 1: Symbol
        if first_char in self._SYMBOLS:
            self.current_token = first_char
            self.current_line = self.current_line[1:]
            self.current_token_type = TokenType.SYMBOL
        
        # Case 2: String Constant
        elif first_char == '"':
            end_quote_index = self.current_line.find('"', 1)
            if end_quote_index == -1:
                raise Exception("Error: Unterminated string constant.")
            
            # Token is the content between the quotes
            self.current_token = self.current_line[1:end_quote_index]
            self.current_line = self.current_line[end_quote_index + 1:]
            self.current_token_type = TokenType.STRING_CONST

        # Case 3: Identifier, Keyword, or Integer
        else:
            # Find the end of the token (stops at whitespace or a symbol)
            token_end = 0
            for i, char in enumerate(self.current_line):
                if char.isspace() or char in self._SYMBOLS:
                    break
                token_end = i
            else:
                token_end = len(self.current_line) - 1

            self.current_token = self.current_line[:token_end + 1]
            self.current_line = self.current_line[token_end + 1:]
            
            # Now, classify it
            if self.current_token.isdigit():
                self.current_token_type = TokenType.INT_CONST
            elif self.current_token in self._KEYWORDS:
                self.current_token_type = TokenType.KEYWORD
                self._current_keyword = self._KEYWORDS[self.current_token]
            else:
                # Check for valid identifier
                if not (self.current_token[0].isalpha() or self.current_token[0] == '_'):
                    raise Exception(f"Error: Invalid identifier '{self.current_token}'")
                self.current_token_type = TokenType.IDENTIFIER

    def token_type(self) -> TokenType:
        """
        Returns the type of the current token.
        @return: The TokenType enum value.
        """
        return self.current_token_type

    def keyWord(self) -> Keyword:
        """
        Returns the keyword which is the current token.
        Should be called only when token_type() is KEYWORD.
        @return: The Keyword enum value.
        """
        if self.current_token_type != TokenType.KEYWORD:
            raise Exception("Error: tokenType is not KEYWORD.")
        return self._current_keyword

    def symbol(self) -> str:
        """
        Returns the character which is the current token.
        Should be called only when token_type() is SYMBOL.
        @return: The symbol character.
        """
        if self.current_token_type != TokenType.SYMBOL:
            raise Exception("Error: tokenType is not SYMBOL.")
        return self.current_token

    def identifier(self) -> str:
        """
        Returns the identifier which is the current token.
        Should be called only when token_type() is IDENTIFIER.
        @return: The identifier string.
        """
        if self.current_token_type != TokenType.IDENTIFIER:
            raise Exception("Error: tokenType is not IDENTIFIER.")
        return self.current_token

    def intVal(self) -> int:
        """
        Returns the integer value of the current token.
        Should be called only when token_type() is INT_CONST.
        @return: The integer value.
        """
        if self.current_token_type != TokenType.INT_CONST:
            raise Exception("Error: tokenType is not INT_CONST.")
        return int(self.current_token)

    def stringVal(self) -> str:
        """
        Returns the string value of the current token, without the
        opening and closing double quotes.
        Should be called only when token_type() is STRING_CONST.
        @return: The string constant.
        """
        if self.current_token_type != TokenType.STRING_CONST:
            raise Exception("Error: tokenType is not STRING_CONST.")
        return self.current_token

    # --- XML Helper Methods ---

    def _token_type_to_xml_tag(self) -> str:
        """Helper to get the string for the XML tag name."""
        if self.current_token_type == TokenType.KEYWORD:
            return "keyword"
        if self.current_token_type == TokenType.SYMBOL:
            return "symbol"
        if self.current_token_type == TokenType.IDENTIFIER:
            return "identifier"
        if self.current_token_type == TokenType.INT_CONST:
            return "integerConstant"
        if self.current_token_type == TokenType.STRING_CONST:
            return "stringConstant"
        return "unknown"

    def _current_token_to_xml(self) -> str:
        """Helper to get the XML-safe string for the token's value."""
        if self.current_token_type == TokenType.SYMBOL:
            return self._XML_ESCAPE.get(self.current_token, self.current_token)
        if self.current_token_type == TokenType.STRING_CONST:
            # String constants are already stripped of quotes
            return self.current_token
        
        # Keywords, Identifiers, Ints
        return self.current_token

# --- Main driver ---

if _name_ == "_main_":
    """
    Main driver for the JackTokenizer.
    Takes one command-line argument:
        1. A filename Xxx.jack or a directory containing .jack files.
    
    For each Xxx.jack file, it creates a corresponding XxxT.xml
    file containing the tokenized output.
    """
    if len(sys.argv) != 2:
        print("Usage: python JackTokenizer.py <filename.jack | directory>")
        sys.exit(1)

    input_path = sys.argv[1]
    jack_files = []

    if os.path.isdir(input_path):
        for filename in os.listdir(input_path):
            if filename.endswith(".jack"):
                jack_files.append(os.path.join(input_path, filename))
    elif os.path.isfile(input_path) and input_path.endswith(".jack"):
        jack_files.append(input_path)
    else:
        print(f"Error: '{input_path}' is not a .jack file or a directory.")
        sys.exit(1)

    if not jack_files:
        print(f"Error: No .jack files found in '{input_path}'.")
        sys.exit(1)
        
    for jack_file in jack_files:
        output_file = os.path.splitext(jack_file)[0] + "T.xml"
        tokenizer = None
        
        print(f"Tokenizing {jack_file} -> {output_file} ...")
        
        try:
            tokenizer = JackTokenizer(jack_file)
            with open(output_file, 'w') as out_file:
                out_file.write("<tokens>\n")
                
                while tokenizer.hasMoreTokens():
                    tokenizer.advance()
                    
                    tag = tokenizer._token_type_to_xml_tag()
                    value = tokenizer._current_token_to_xml()
                    
                    out_file.write(f"  <{tag}> {value} </{tag}>\n")

                out_file.write("</tokens>\n")
                
        except Exception as e:
            print(f"An error occurred while processing {jack_file}: {e}")
            
        finally:
            if tokenizer:
                tokenizer.close()
                
    print("Tokenization complete.")