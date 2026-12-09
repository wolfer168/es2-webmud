

#include <ansi.h>
#include <dbase.h>

#define MAX_MSG_BUFFER 500

static string *msg_buffer = ({});

// 剛送出提示字元「> 」、後面還沒有任何輸出（使用者指示，2026-12-09）。
// 這時冒出來的訊息（心跳、別人的動作、丹爐藥香等）會接在「> 」同一行，
// zMUD 的觸發如果從行首比對就對不到，所以先補一個換行讓它從新的一行開始。
static int prompt_pending;

// 訊息開頭（略過色碼）是不是已經換行。
private int
starts_with_newline(string msg)
{
    int i = 0, n = strlen(msg);

    while( i < n && msg[i] == 27 ) {
	while( i < n && msg[i] != 'm' ) i++;
	i++;
    }
    return i < n && (msg[i] == '\n' || msg[i] == '\r');
}

// 送出訊息；提示字元之後的第一則主動訊息先換行。
// 自己下指令時的回應不補（玩家按 Enter 時用戶端已經換行）。
private void
send_message(string msg)
{
    if( prompt_pending ) {
	prompt_pending = 0;
	if( msg != ""
	&&  !(this_player() == this_object() && query_verb())
	&&  !starts_with_newline(msg) )
	    receive("\n");
    }
    receive( msg );
}

void
receive_message(string msgclass, string msg)
{
    object link;
    string subclass, *ch;

    if( ! msg ) return;

    if( ! interactive(this_object()) ) {
        this_object()->relay_message(msgclass, msg);
        return;
    }

    sscanf(msgclass, "%s:%s", subclass, msgclass);

    switch(subclass)
    {
    case "channel":
	if( !objectp(link = this_object()->link())
	||  !pointerp(ch = link->query("channels"))
	||  member_array(msgclass, ch)==-1 )
	    return;
	break;
    case "outdoor":
	if( !environment() || !environment()->query("outdoors") )
	    return;
	break;
    default:
	if( this_player()
	&&  (this_player() != this_object()) 
	&&  !this_player()->visible(this_object()) )
	    return;
    }

    if( query_temp("block_msg/all")
    ||	query_temp("block_msg/" + msgclass) )
	return;

    if( in_input(this_object()) || in_edit(this_object()) ) {
        if( sizeof(msg_buffer) < MAX_MSG_BUFFER )
            msg_buffer += ({ msg });
    } else
	send_message( msg );
}

private void
write_prompt()
{
    object link = this_object()->link();

    // 網頁玩家結束等待輸入、回到指令狀態：通知網頁恢復背景狀態查詢（暫停見 feature/user/input.c）。
    // 魂飛魄散後選種族時暫停記號在連線物件上，進入遊戲後由新身體這裡恢復。
    if( query_temp("webhud/input_wait")
    ||  (objectp(link) && link->query_temp("webhud/input_wait")) ) {
	delete_temp("webhud/input_wait");
	if( objectp(link) ) link->delete_temp("webhud/input_wait");
	receive("@@WEBHUD|READY\n");
    }
    if( sizeof(msg_buffer) )
    {
	receive(BOLD "[輸入時暫存訊息]\n" NOR);
	foreach(string msg in msg_buffer)
	    receive(msg);
	msg_buffer = ({});
    }
    receive("> ");
    prompt_pending = 1;
}

private void
receive_snoop(string msg)
{
    receive("※" + msg);
}

