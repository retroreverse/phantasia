"""Phantasia names and editorial style, applied after layout-sensitive generation.

Keep these replacements lexical: literals, preprocessor order, declarations and
expressions must reach Borland unchanged apart from identifier spelling/comments.
Addresses in this file are provenance, never substitutes for game-domain names.
"""
import collections
import hashlib
import json
import re
from types import SimpleNamespace

from csplit import split
from cdecl import Decl, sig, function_locals
import datafmt


DATA_NAMES = {
    'd07_0000': 'phantasia_module',
    'd07_003d': 'phantasia_messages',
    'd07_0041': 'demo_mode',
    'd07_0043': 'phantasia_module_id',
    'd08_0000': 'command_table',
    'd09_0000': 'race_templates',
    'd09_04de': 'shop_inventory',
    'd09_0532': 'illegal_command_text',
    'd09_0543': 'too_far_text',
    'd09_054c': 'illegal_spell_text',
    'd09_055b': 'not_enough_mana_text',
    'd09_057c': 'already_better_text',
    'd09_05a3': 'no_improvement_text',
    'd09_05d0': 'help_message',
    'd09_05d2': 'message_buffer',
    'd09_09d2': 'high_scores_database',
    'd09_09d6': 'players_database',
    'd09_09da': 'void_file',
    'd09_09de': 'unused_game_file',  # Only fclose uses it; the original purpose is unknown.
    'd09_09e2': 'monsters_file',
    'd09_09e6': 'grail_location',
    'd09_09f8': 'current_monster',
    'd09_09fc': 'active_monsters',
    'd09_0a00': 'monster_templates',
    'd09_0a04': 'scan_player',
    'd09_0a08': 'game_players',
    'd09_0a0c': 'unused_player_slot',  # Unreferenced zero slot before current_player.
    'd09_0a10': 'current_player',
    'd09_0a14': 'shop_mana_name',
    'd09_0a19': 'shop_shield_name',
    'd09_0a20': 'shop_book_name',
    'd09_0a25': 'shop_sword_name',
    'd09_0a2b': 'shop_charm_name',
    'd09_0a31': 'shop_quicksilver_name',
    'd09_0a3d': 'shop_blessing_name',
    'd10_0008': 'death_messages',
    'd10_0020': 'character_titles',
    'd10_0080': 'region_messages',  # Catalog messages 80..95; row = circle, column = quadrant.
    'd10_00a0': 'region_names',
    'd11_0000': 'encounter_count',
    'd12_0000': 'attack_damage',
    'd15_0000': 'registration_alphabet',
}

# The descriptions explain the job, rather than restating the calling convention.
FUNCTIONS = {
    '2:0000': ('phantasia_init', 'Open the Phantasia files, allocate the game tables and register our callbacks.'),
    '2:013d': ('phantasia_logon', 'Show the Phantasia logon announcement.'),
    '2:016f': ('phantasia_input', 'Handle entry, character creation and commands for this user.'),
    '2:0966': ('phantasia_hangup', 'Save an active character when its user disconnects.'),
    '2:0a56': ('phantasia_midnight', 'Leave the midnight callback empty.'),
    '2:0a5e': ('delete_character', 'Remove the character belonging to a deleted account.'),
    '2:0aa0': ('phantasia_shutdown', 'Close the game files and message catalog at shutdown.'),
    '2:0b14': ('show_menu', 'Select a module substate and print its catalog message.'),
    '2:0b38': ('show_race_menu', 'Offer the race choices allowed by the user\'s access key.'),
    '2:0b58': ('roll_character', 'Roll a race\'s starting statistics and offer the result for acceptance.'),
    '2:0e11': ('check_menu_range', 'Reject a menu choice outside the inclusive bounds.'),
    '2:0e39': ('answer_is_yes', 'Accept a single affirmative answer.'),
    '2:0e74': ('load_world_files', 'Load the monster templates, seed the game rolls and open the void file.'),
    '2:0f82': ('enter_world', 'Announce the character, restore its play state and draw the game screen.'),
    '2:1043': ('enter_phantasia', 'Attach this user to Phantasia and display the entry menu.'),
    '2:1061': ('show_game_status', 'Report the ruler, Valar, council, leading characters and latest death.'),
    '2:14af': ('show_entry_menu', 'Display the Phantasia entry menu using our message catalog.'),
    '3:0000': ('find_command', 'Find a command in the alphabetically sorted command table.'),
    '3:00dc': ('dispatch_command', 'Look up a command, check its flags and call its handler.'),
    '3:021b': ('leave_world', 'Leave play when the character\'s current state permits it.'),
    '3:02c1': ('command_stats', 'Display the character\'s detailed statistics.'),
    '3:02ce': ('command_north', 'Move north by the character\'s allowed travel distance.'),
    '3:0347': ('command_south', 'Move south by the character\'s allowed travel distance.'),
    '3:03c3': ('command_east', 'Move east by the character\'s allowed travel distance.'),
    '3:043c': ('command_west', 'Move west by the character\'s allowed travel distance.'),
    '3:04b8': ('travel_to', 'Announce a departure and arrival if the character can travel.'),
    '3:0559': ('announce_departure', 'Tell the other characters here that this character is leaving.'),
    '3:0586': ('arrive_at', 'Move the character, announce its arrival and check the new surroundings.'),
    '3:0610': ('command_look', 'Describe the current place and any monster attacking the character.'),
    '3:06d0': ('show_nearby_players', 'List characters here and in the four neighboring directions.'),
    '3:0a10': ('command_fight', 'Translate the combat command into a player attack choice.'),
    '3:0b61': ('command_rest', 'Announce a rest and recover energy and mana.'),
    '3:0baf': ('command_who', 'List the characters currently playing.'),
    '3:0bbf': ('command_help', 'List help topics or select the requested catalog entry.'),
    '3:0d32': ('command_suicide', 'End the character\'s life by its own choice.'),
    '3:0d5b': ('command_hunt', 'Start a monster encounter when hunting is allowed.'),
    '3:0df6': ('command_cast', 'Translate a spell name into its combat spell choice.'),
    '3:0f77': ('command_cloak', 'Spend mana to cloak, or remove the character\'s cloak.'),
    '3:108b': ('command_say', 'Send the user\'s words to the other characters at this location.'),
    '3:1113': ('command_announce', 'Broadcast the user\'s announcement to everyone playing.'),
    '3:1196': ('reset_world_notices', 'Recreate the death notice, message of the day and treasury files.'),
    '3:125a': ('command_move', 'Check the requested coordinates against the character\'s travel allowance.'),
    '3:13cd': ('command_buy', 'Quote the trading post\'s stock and handle a purchase.'),
    '3:1e34': ('command_leave_shop', 'Leave the trading post and return to the surrounding world.'),
    '3:1eb0': ('command_motd', 'Replace the message of the day with the user\'s text.'),
    '3:1f35': ('command_sysop', 'Handle the sysop\'s healing, reset and crown commands.'),
    '3:2033': ('command_scores', 'Print the high-score heading and the leading characters.'),
    '3:205d': ('command_collect', 'Let the king withdraw the accumulated gold taxes.'),
    '3:217f': ('command_bestow', 'Schedule the king\'s gift of gold to another active character.'),
    '3:22f1': ('command_heal', 'Schedule a Valar healing for the named active character.'),
    '3:2390': ('find_active_player', 'Find a playing character by its displayed name.'),
    '3:2407': ('command_status', 'Display the current state of the realm.'),
    '3:2414': ('command_seek', 'Use the palantir to estimate the distance to the Grail.'),
    '3:2599': ('command_transport', 'Schedule the king\'s transport order for another character.'),
    '3:2637': ('command_curse', 'Schedule the king\'s curse for another character.'),
    '3:26d5': ('command_bless', 'Schedule a blessing for the named active character.'),
    '4:0000': ('init_character', 'Clear a new character\'s statistics and roll its gold and starting position.'),
    '4:022d': ('game_random', 'Return the next game roll as a fraction below one.'),
    '4:024b': ('show_status_panel', 'Draw the location, energy, mana, strength and current status.'),
    '4:0441': ('show_character_stats', 'Print the character\'s attributes, possessions and blessings.'),
    '4:08d3': ('character_status', 'Choose the short description of a character\'s current state.'),
    '4:097b': ('move_current_player', 'Move the current character and update its circle and location flags.'),
    '4:0f60': ('move_player', 'Move a specified character and update its circle and location flags.'),
    '4:1457': ('world_distance', 'Measure the straight-line distance between two world coordinates.'),
    '4:14a0': ('update_character', 'Apply level gains, burdens, poison, rings and age to the character.'),
    '4:1bfa': ('advance_level', 'Award the race\'s attribute gains and handle rank milestones.'),
    '4:1f67': ('experience_level', 'Convert accumulated experience into a whole character level.'),
    '4:1fd7': ('character_death', 'Apply death protections or record the character\'s final death.'),
    '4:2454': ('broadcast_here', 'Flush the prepared message to other characters at these coordinates.'),
    '4:254f': ('broadcast_world', 'Flush the prepared message to every other character playing.'),
    '4:25d5': ('character_title', 'Choose the race or rank title, marking a character that owns a crown.'),
    '4:2684': ('describe_location', 'Choose the region name and catalog description for this position.'),
    '4:29d7': ('random_world_event', 'Roll for a wandering event and apply its reward or penalty.'),
    '4:2f31': ('award_treasure', 'Credit gold and gems, then collect the king\'s share as tax.'),
    '4:3175': ('change_play_state', 'Save the previous play state, or restore it after an encounter.'),
    '4:31d6': ('recover_character', 'Restore energy and mana, with a chance of disturbing a monster.'),
    '4:335d': ('list_players', 'Show active characters subject to blindness and cloaking rules.'),
    '4:3582': ('save_character', 'Save the current character and refresh its high-score entry.'),
    '4:35c9': ('update_high_score', 'Insert a high-score record or improve the character\'s existing entry.'),
    '4:376e': ('show_high_scores', 'Print up to ten high-score records in database order.'),
    '4:3861': ('enter_trading_post', 'Select the trading state and display its catalog greeting.'),
    '4:3878': ('claim_throne', 'Transfer an unattended throne and announce the new king.'),
    '4:3a36': ('show_command_help', 'Print the selected command\'s help or offer the topic list.'),
    '4:3a69': ('print_game_message', 'Print a game message through catalog entry 76.'),
    '4:3a85': ('show_surroundings', 'Describe the current region and the nearby characters.'),
    '5:0000': ('monster_encounter', 'Start an encounter or let the current monster take its turn.'),
    '5:0386': ('choose_monster', 'Choose a monster using the character\'s level and encounter flags.'),
    '5:0518': ('monster_attack', 'Apply the monster\'s special attack or its ordinary damage roll.'),
    '5:1202': ('end_encounter', 'Clear this user\'s monster and restore the previous play state.'),
    '5:125a': ('damage_monster', 'Apply a player hit, then resolve retaliation or the victory reward.'),
    '5:14cd': ('prepare_monster', 'Copy a monster template and scale it for the character and encounter.'),
    '5:1a9f': ('copy_monster_name', 'Copy a name from a randomly selected active monster record.'),
    '5:1b16': ('find_treasure', 'Roll the monster\'s treasure and apply the discovery to the character.'),
    '5:2c8c': ('survive_curse', 'Consume a charm or amulet, otherwise weaken and poison the character.'),
    '5:2d5a': ('scramble_stats', 'Exchange two randomly chosen character attributes.'),
    '6:0000': ('player_attack', 'Dispatch the player\'s selected combat action.'),
    '6:0059': ('melee_attack', 'Roll a melee hit and wear down the monster\'s strength.'),
    '6:019e': ('skirmish_attack', 'Roll a skirmish hit and wear down the monster\'s speed.'),
    '6:02e3': ('evade_monster', 'Try to escape the monster using speed and brains.'),
    '6:040b': ('unused_combat_action', 'Leave the unused fourth combat action empty.'),
    '6:0413': ('nick_monster', 'Nick the monster for experience and risk making it faster.'),
    '6:0608': ('outwit_monster', 'Try the encounter\'s one chance to ally or luck out.'),
    '6:0753': ('use_combat_ring', 'Activate an owned ring for the encounter and count its remaining uses.'),
    '6:07d1': ('cast_combat_spell', 'Check the spell\'s magic and mana requirements and apply its effect.'),
    '6:114b': ('wrap_game_text', 'Break game text at word boundaries to fit the requested width.'),
    '6:11a3': ('next_word_length', 'Measure the next word with its leading whitespace.'),
    '6:1228': ('center_game_text', 'Wrap the text and center each carriage-return-delimited line.'),
    '6:12e7': ('start_game_timers', 'Schedule the idle reset and character event timers.'),
    '6:130f': ('reset_idle_counters', 'Clear idle counters for active characters and reschedule the timer.'),
    '6:1387': ('process_player_events', 'Age active characters and deliver their pending royal or Valar events.'),
    '6:17ce': ('module_registration', 'Return the module\'s existing registration text for the host.'),
    '6:183e': ('format_registration', 'Format the module\'s existing registration text.'),
}
FUNCTION_NAMES = {
    f'ewe_seg{int(a.split(":")[0])}_{a.split(":")[1]}': name
    for a, (name, comment) in FUNCTIONS.items()
}
FUNCTION_NAMES.update({'ewe_seg1_01a8': 'fabs', 'ewe_seg1_0b4d': 'sqrt', 'ewe_seg1_0b96': 'floor'})

# Shared offset spellings in the verified player/class views. Read through the
# status panel, movement, level-up and timer routines before assigning meanings.
FIELD_NAMES = {
    'd0037': 'experience', 'd003f': 'level', 'd0047': 'strength',
    'd004f': 'sword', 'd0057': 'might', 'd005f': 'energy',
    'd0067': 'max_energy', 'd006f': 'shield', 'd0077': 'quickness',
    'd007f': 'quicksilver', 'd0087': 'speed', 'd008f': 'magic',
    'd0097': 'mana', 'd009f': 'brains', 'd00a7': 'poison',
    'd00af': 'gold', 'd00b7': 'gems', 'd00bf': 'sin',
    'd00c7': 'x', 'd00cf': 'y', 'd00d7': 'bestowed_gold',
    'd00df': 'unused_stat', 'i00e7': 'ring', 'i00e9': 'ring_left',
    'i00eb': 'ring_in_use', 'l00ed': 'age', 'i00f1': 'age_bracket',
    'i00f6': 'extra_lives', 'i00f8': 'crowns', 'i00fa': 'charms',
    'i00fc': 'amulets', 'i00fe': 'holy_water', 'i0100': 'idle',
    'i0102': 'state', 'i0104': 'saved_state', 'i0108': 'unused_counter',
    'i010a': 'palantir', 'i010c': 'blessing', 'i010e': 'virgin',
    'i0110': 'blind', 'd0112': 'circle', 'i0122': 'at_throne',
    'i0124': 'beyond_no_return', 'i0126': 'in_dead_marshes',
    'd0000': 'brains_per_level', 'd0008': 'mana_per_level',
    'd0010': 'poison_factor', 'd0018': 'carrying_capacity',
    'd004a': 'strength_growth', 'd0062': 'mana_growth',
    'd007a': 'energy_growth', 'd0092': 'brains_growth', 'd00aa': 'magic_growth',
    'stat47': 'strength', 'stat8f': 'magic', 'stat97': 'mana',
    'stat9f': 'brains', 'statbf': 'sin', 'pending_first': 'charms',
    'pending_second': 'amulets',
}

TYPE_NAMES = {
    'Part01User': 'PhantasiaUser', 'Part01Command': 'PhantasiaCommand',
    'Part01Record': 'CharacterRecord', 'Part01WorldRecord': 'MonsterImage',
    'Part01Coordinates': 'CharacterPosition', 'Part01Responses': 'CommandResponses',
    'Part01ScoreRecord': 'CharacterStanding', 'Part01StatRange': 'RaceStatRoll',
    'Part01ClassTemplate': 'RaceTemplate',
}

# Preserve peculiar behavior, literal order and calling conventions exactly.
QUIRKS = {
    'phantasia_input': 'The demo access expression keeps the original logical-not precedence (sic).',
    'monster_attack': 'Both gotos share the ordinary attack expression so its literal stays last (sic).',
    'copy_monster_name': 'The source name remains a sprintf format string, as originally compiled (sic).',
    'wrap_game_text': 'Unsigned indices preserve the original pointer arithmetic (sic).',
    'next_word_length': 'Keep the -Og override and the early empty-string test for Borland (sic).',
    'center_game_text': 'Return the original local buffer despite its expired lifetime (sic).',
    'format_registration': 'Retain the original writable literal and its explicit trailing NUL (sic).',
}

PLACEHOLDERS = re.compile(r'\b(?:d\d\d_\w+|s_\w+|loc_\w+)\b')
# Skip strings and comments even within preprocessor lines.
LEXICAL = re.compile(r'/\*.*?\*/|//[^\n]*|"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'|[A-Za-z_]\w*', re.S)
IDENTIFIER = re.compile(r'[A-Za-z_]\w*\Z')


def renamed(word):
    for table in (DATA_NAMES, FUNCTION_NAMES, FIELD_NAMES, TYPE_NAMES):
        if word in table:
            return table[word]
    base, sep, suffix = word.partition('__')
    if sep and base in FUNCTION_NAMES:
        return FUNCTION_NAMES[base] + sep + suffix
    m = re.fullmatch(r'(p\d\d[a-z]?_)(\w+)', word)
    if m and m[2] in TYPE_NAMES:
        return m[1] + TYPE_NAMES[m[2]]
    return word


def rename(text):
    return LEXICAL.sub(lambda m: renamed(m[0]) if IDENTIFIER.fullmatch(m[0]) else m[0], text)


def annotate_structs(text, gen):
    """Compute packed Borland member offsets; annotate every declarator, including arrays."""
    sh = SimpleNamespace(typedef_decl={}, declstream=[])
    du = datafmt.DataUnits(gen)
    out = []; aligned = False; count = 0
    for item in split(text):
        kind, source = item[:2]
        if kind == 'pp':
            m = re.match(r'#\s*pragma\s+option\b(.*)', source)
            if m:
                for flag in m[1].split():
                    if flag == '-a': aligned = True
                    elif flag == '-a-': aligned = False
            sh.declstream.append(('pp', source))
        if kind == 'decl':
            d = Decl(source)
            if 'typedef' in d.storage:
                for dd in d.decls:
                    sh.typedef_decl[dd['name']] = (d, dd, aligned)
            sh.declstream.append(('decl', source))
            toks = d.spec_toks
            brace = next((i for i, t in enumerate(toks) if t[3] == '{'), None)
            if brace is not None:
                depth = 0
                for t in toks[brace:]:
                    if t[3] == '{': depth += 1
                    elif t[3] == '}':
                        depth -= 1
                        if not depth: end = t[1]; break
                start = toks[brace][2]
                body = source[start:end]
                member_offset = 0; pos = 0; edits = []
                for member in body.split(';'):
                    if not sig(member): pos += len(member) + 1; continue
                    md = Decl(member + ';')
                    for dd in md.decls:
                        node, unsized = du.tree(sh, md, dd, aligned)
                        assert not unsized
                        if aligned and member_offset % 2 and not datafmt.bytes_only(node): member_offset += 1
                        edits.append((start + pos + dd['nb'], f' /* +0x{member_offset:02X} */'))
                        member_offset += node['size']; count += 1
                    pos += len(member) + 1
                for at, annotation in reversed(edits): source = source[:at] + annotation + source[at:]
        out.append(source)
    return ''.join(out), count


def significant(text):
    """Hash lexical tokens, including complete literal spelling, but excluding comments/space."""
    # csplit treats preprocessor lines atomically. Tokenize their contents too.
    from csplit import tokens
    result = []
    for kind, a, b in tokens(text):
        if kind == 'pp': result.extend(significant(text[a + 1:b]))
        elif kind not in ('ws', 'comment'): result.append(text[a:b])
    return result


def check_global_shadows(text, unit):
    """Reject a domain name that would bind a former global reference to a local."""
    typenames = set()
    for item in split(text):
        if item[0] == 'decl':
            declaration = Decl(item[1])
            if 'typedef' in declaration.storage:
                typenames.update(dd['name'] for dd in declaration.decls)
        elif item[0] == 'func':
            shadows = function_locals(item[3], item[1][len(item[3]):], typenames)
            clashes = shadows & (set(DATA_NAMES.values()) | set(FUNCTION_NAMES.values()))
            assert not clashes, f'{unit} {item[2]}: renamed globals shadowed by {sorted(clashes)}'


def prune_unused_typedefs(text):
    """Drop context-only alias types left behind after literal pooling and ownership selection.

    A type must have no word-token uses outside its own declaration. Iterate to
    remove the now-unused dependencies as well; a struct tag use keeps its body.
    """
    from csplit import tokens
    removed = 0
    while True:
        items = split(text)
        words = collections.Counter()
        for kind, a, b in tokens(text):
            if kind == 'word': words[text[a:b]] += 1
            elif kind == 'pp': words.update(re.findall(r'[A-Za-z_]\w*', text[a:b]))
        out = []; changed = False
        for item in items:
            source = item[1]
            if item[0] == 'decl':
                d = Decl(source)
                if 'typedef' in d.storage and d.decls:
                    own_words = collections.Counter(t[3] for t in sig(source) if t[0] == 'word')
                    names = [dd['name'] for dd in d.decls] + [tag for _, tag in d.tagdefs]
                    if all(words[name] == own_words[name] for name in names):
                        changed = True; removed += len(d.decls); continue
            out.append(source)
        text = ''.join(out)
        if not changed: return text, removed


def finish(gen):
    """Style the final C without changing token order or touching layout planning."""
    counts = collections.Counter(); members = 0; functions = 0; proofs = {}; pruned = 0
    for obj in gen.p.objects:
        name = obj['name'] if obj.get('code') else obj['dname']
        path = gen.p.out / (name + '.C')
        original = path.read_text('latin1')
        counts.update(PLACEHOLDERS.findall(original))
        text = rename(original)
        check_global_shadows(text, path.name)
        text, removed = prune_unused_typedefs(text); pruned += removed
        expected = significant(text)
        text, n = annotate_structs(text, gen); members += n
        output = []
        for item in split(text):
            if item[0] == 'func':
                function = item[2]
                addr = next(a for a, (name, _) in FUNCTIONS.items() if name == function)
                summary = FUNCTIONS[addr][1]
                seg, off = addr.split(':')
                lines = ['/*', ' * ' + summary]
                if function in QUIRKS: lines.append(' * ' + QUIRKS[function])
                lines += [f' * Original address: {int(seg):02X}:{off.upper()}.', ' */']
                output.append('\n'.join(lines) + '\n'); functions += 1
            output.append(item[1])
        text = ''.join(output)
        text = text.replace('Each object is named for its offset.', 'Game-domain names retain their address provenance in gen/humanize.py.')
        header_end = text.index('*/')
        text = text[:header_end] + '\n * Keep Borland pragma order, typed far/near views and literal placement (sic). ' + text[header_end:]
        # Semantic guard: only known identifier replacements and comments are allowed.
        actual = significant(text)
        assert actual == expected, f'{path.name}: editorial pass changed non-name tokens'
        assert not PLACEHOLDERS.search(text), f'{path.name}: unnamed data or label'
        proofs[path.name] = hashlib.sha256(json.dumps(actual).encode()).hexdigest()
        path.write_text(text, encoding='latin1')
    assert set(counts) == set(DATA_NAMES), 'Update the domain table for every new data object'
    gen.fn_name = {addr: FUNCTION_NAMES.get(name, name) for addr, name in gen.fn_name.items()}
    (gen.p.out / 'FUNCTIONS.JSON').write_text(json.dumps({name: list(addr) for addr, name in sorted(gen.fn_name.items())}, indent=0))
    result = dict(data_names_before=len(counts), data_uses_before=sum(counts.values()),
                  data_names_after=0, data_uses_after=0, functions=functions,
                  annotated_members=members, pruned_typedefs=pruned, token_sha256=proofs)
    (gen.p.out / 'HUMANIZE.JSON').write_text(json.dumps(result, indent=2) + '\n')
    print(f'Humanized {len(counts)} data names ({sum(counts.values())} uses), {functions} functions, {members} members; pruned {pruned} unused typedefs')
