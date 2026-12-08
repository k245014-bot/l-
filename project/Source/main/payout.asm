.code

PUBLIC GetPayMedal

; ============================================================
; GetPayMedal
;
; RCX = 小役ID
;
; 戻り値 EAX = 払い出し枚数
;
; 小役ID
;  0      = ハズレ
;  1～4   = 共通ベルA～D
;  5～8   = リプレイA～D
;  9      = スイカ
; 10～11  = 弱チェリーA・B
; 12～13  = 強チェリーA・B
; 14      = チャンス
; 15      = チャンスリプレイ
; 16～19  = 押し順ベルA～D
; ============================================================

GetPayMedal PROC

    ; 共通ベル A～D
    cmp ecx, 1
    jb CHECK_WATERMELON
    cmp ecx, 4
    jbe PAY_BELL

CHECK_WATERMELON:

    ; スイカ
    cmp ecx, 9
    je PAY_WATERMELON

    ; 押し順ベル A～D
    cmp ecx, 16
    jb NO_PAYOUT
    cmp ecx, 19
    jbe PAY_ORDER_BELL

    ; その他
    jmp NO_PAYOUT

PAY_BELL:
    mov eax, 2
    ret

PAY_WATERMELON:
    mov eax, 3
    ret

PAY_ORDER_BELL:
    mov eax, 10
    ret

NO_PAYOUT:
    xor eax, eax
    ret

GetPayMedal ENDP

END