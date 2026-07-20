ALGORITHM CONSTANTS AND CORE VARIABLES:

- VOWEL_DIGRAPHS = ['ee', 'ea', 'oo', 'ai', 'ay', 'oa', 'ou', 'ie']
- CONSONANT_DIGRAPHS = ['th', 'sh', 'ch', 'gh', 'ph', 'wh', 'ck', 'ng']
- VOWELS = ['a', 'e', 'i', 'o', 'u', 'y']
- PLOSIVES = ['b', 'c', 'd', 'g', 'k', 'p', 't']
- FRICATIVES = ['f', 'h', 's', 'v', 'z']
- LIQUIDS = ['l', 'm', 'n', 'r']
- RARES = ['j', 'q', 'w', 'x']
- PHONETIC_GROUPS = [VOWEL_DIGRAPHS, CONSONANT_DIGRAPHS, VOWELS, PLOSIVES, FRICATIVES, LIQUIDS, RARES]


FUNCTIONS SPECIFICATION:

1. FUNCTION: shift_chunk_in_group
   DESCRIPTION: Takes a single character or a two-letter digraph string, identifies its matching phonetic group array, shifts its position within that array by a given value while preserving case or title-case formatting, and returns the newly shifted string.
   ARGUMENTS:
     - chunk: str
     - n: int
     - groups: list[list[str]]
   RETURNS: str

2. FUNCTION: encode_word
   DESCRIPTION: Processes an isolated alphabetic word token. Scans sequentially for valid vowel or consonant digraphs, shifts single characters or digraphs using phonetic groups, protects any trailing 'e' from shifting at the absolute end of the word string, and returns the modified word string.
   ARGUMENTS:
     - word: str
     - n: int
     - groups: list[list[str]]
     - vowel_digraphs: list[str]
     - consonant_digraphs: list[str]
   RETURNS: str

3. FUNCTION: glossashift
   DESCRIPTION: Serves as the primary system entry point for encoding. Sets up all static phonetic array groups, parses the raw input string text into alphabetic and non-alphabetic token lists, loops through the tokens to selectively run alphabetic blocks through the word-encoding function, and joins the results back together.
   ARGUMENTS:
     - message: str
     - n: int
   RETURNS: str

4. FUNCTION: glossashift_decode
   DESCRIPTION: Decodes an encoded message by performing a symmetrical inversion, multiplying the integer shift step by -1 and invoking the core glossashift encoding function.
   ARGUMENTS:
     - message: str
     - n: int
   RETURNS: str


ENTRY POINT CALLS:

message = "Thank you for choosing Ikali. You have purchased a Daily pack of 180MB of Data valid until 17-07-2026 11:31"
shift = 1

encoded_result = glossashift(message, shift)
decoded_result = glossashift_decode(encoded_result, shift)