<?php
/**
 * @brief CaMykSAdminLogin plugin, french dictionary.
 * @details Plugin / Dictionary
 * @author CaMykS Team <camyks.contact@gmail.com>
 * @version 1.0pre0
 * @date Creation: Nov 2026
 * @date Modification: Nov 2026
 * @copyright 2026 CaMykS Team
 * @note This program is distributed as is - WITHOUT ANY WARRANTY,
 * without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 */
$locales = array(
    /* General */
    'Login_Title'                       => 'Connexion',
    'Login_Content'                     => 'Veuillez saisir vos identifiants pour acc&eacute;der &agrave; l\'administration.',
    'Login_Access'                      => 'Acc&eacute;der',
    'Login_Login'                       => 'Identifiant',
    'Login_Password'                    => 'Mot de passe',
    'Login_Language'                    => 'Langue',
    'Login_ConnectionNotSecured'        => 'Attention : Votre connexion n\'est pas s&eacute;curis&eacute;e. Vous prenez un risque en vous connectant, vos identifiants seront transmis en clair vers le serveur.',

    /* Messages & Errors */
    'Error_InvalidCredentials'          => 'Identifiant ou mot de passe incorrect.',
    'Error_AccountDisabled'             => 'Ce compte est d&eacute;sactiv&eacute;.',
    'Error_AccountNotConfirmed'         => 'Ce compte n\'a pas encore &eacute;t&eacute; confirm&eacute;.',
    'Error_AuthenticationFailed'        => 'L\'authentification a &eacute;chou&eacute;.',
    'Error_2FAFailed'                   => 'Code de s&eacute;curit&eacute; 2FA invalide.',
    'Message_LoggedOut'                 => 'Vous avez &eacute;t&eacute; d&eacute;connect&eacute; avec succ&egrave;s.',

    /* 2FA Form */
    '2FA_Title'                         => 'Validation en deux &eacute;tapes',
    '2FA_Content'                       => 'Veuillez saisir le code de v&eacute;rification g&eacute;n&eacute;r&eacute; par votre application d\'authentification.',
    '2FA_Code'                          => 'Code de s&eacute;curit&eacute;',
    '2FA_Confirm'                       => 'Valider',
    '2FA_BackToLogin'                   => 'Retour &agrave; la connexion',

    /* External / OAuth Auth */
    'OAuth_OrLoginWith'                 => 'Ou connectez-vous avec',
);
?>
