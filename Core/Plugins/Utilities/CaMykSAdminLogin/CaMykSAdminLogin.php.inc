<?php
/**
 * @brief CaMykSAdminLogin utility plugin.
 * @details Plugin / Utility Engine
 * @author CaMykS Team <camyks.contact@gmail.com>
 * @version 1.0pre2
 * @date Creation: Nov 2026
 * @date Modification: Nov 2026
 * @copyright 2026 CaMykS Team
 * @note This program is distributed as is - WITHOUT ANY WARRANTY;
 * without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 */

namespace CaMykS2\Plugins\Utilities\CaMykSAdminLogin;

use CaMykS2\Plugin;
use CaMykS2\HTMLForm;

/**
 * CaMykSAdminLogin class.
 */
final class CaMykSAdminLogin extends Plugin {

    /**
     * @var string $action
     * @brief Current action to execute in admin login.
     */
    protected string $action = 'Login';

    /**
     * @var object|null $theme
     * @brief Link to current theme.
     */
    protected ?object $theme = null;

    /**
     * @var object|null $template
     * @brief Link to current template.
     */
    protected ?object $template = null;

    /**
     * @var HTMLForm|null $loginForm
     * @brief Login form object.
     */
    protected ?HTMLForm $loginForm = null;

    /**
     * @var string $submittedLogin
     * @brief Login submitted by user.
     */
    protected string $submittedLogin = '';

    /**
     * @var string $message
     * @brief Status/error message to display.
     */
    protected string $message = '';

    /**
     * @var string $messageType
     * @brief Message type ('error', 'message', 'warning').
     */
    protected string $messageType = 'error';

    /**
     * @var array $availableLanguages
     * @brief Available admin languages.
     */
    protected array $availableLanguages = array();

    /**
     * @var string $selectedLanguage
     * @brief Currently selected admin language.
     */
    protected string $selectedLanguage = '';

    /**
     * @var array $externalAuthProviders
     * @brief External auth (OAuth/SSO) providers list.
     */
    protected array $externalAuthProviders = array();

    /**
     * Class constructor.
     * @param string|null $location
     * @return void
     */
    public function __construct(?string $location=null) {
        /* Override Plugin variables */
        $this->pluginType = 'Utility';

        /* Execute parent construct */
        parent::__construct($location);
    }

    /* Mark: Override Plugin methods */

    /**
     * Initialise plugin in admin mode.
     * @param array $params
     * @return void
     */
    public function initialise(array $params=array()): void {
        global $CaMykS;
        parent::initialise($params);

        /* Load locales */
        $this->load_locales();

        /* Link theme and template */
        $this->theme = &$CaMykS->currentTheme;
        $this->template = &$CaMykS->currentTemplate;

        /* Check and load available admin languages */
        $adminLangs = (array)$CaMykS->get_configValue('Admin_Languages', array());
        if (count($adminLangs) > 1) {
            foreach ($adminLangs as $lang) {
                $this->availableLanguages[$lang] = language_getName($lang);
            }
            $this->selectedLanguage = $CaMykS->get_currentLanguageValue();
        }

        /* Check for flash message from session */
        if (($msg = $CaMykS->pop_sessionValue('AdminLogin_Message', null)) !== null) {
            $this->message = $msg['Content'] ?? '';
            $this->messageType = $msg['Type'] ?? 'message';
        }

        /* Determine action */
        $this->action = http_getStringRequest('AdminAction', 'Login');

        /* Route action */
        switch ($this->action) {
            case 'Logout':
                $this->execute_Logout();
                break;
            case 'CheckLogin':
                $this->execute_CheckLogin();
                break;
            case 'Display2FA':
                $this->initialise_Display2FA();
                break;
            case 'Check2FA':
                $this->execute_Check2FA();
                break;
            case 'OAuthLogin':
                $this->execute_OAuthLogin();
                break;
            case 'OAuthCallback':
                $this->execute_OAuthCallback();
                break;
            case 'Login':
            default:
                $this->initialise_Login();
                break;
        }
    }

    /* Mark: Action initialisation / execution methods */

    /**
     * Initialise login form.
     * @return void
     */
    protected function initialise_Login(): void {
        /* Check for external authentication providers (OAuth / SSO) */
        $this->load_externalAuthProviders();

        /* Build login form */
        $this->loginForm = new HTMLForm(array(
            'Name'   => 'AdminLoginForm',
            'Action' => $this->get_actionLink(),
            'Method' => 'POST',
        ));
        $this->loginForm->add_hidden('AdminAction', 'CheckLogin');

        /* Update layout */
        $this->update_selectedLayout('Login');
    }

    /**
     * Execute login credentials verification.
     * @return void
     */
    protected function execute_CheckLogin(): void {
        global $CaMykS;

        $login = http_getStringRequest('adminUser', '');
        $password = http_getStringRequest('adminPassword', '');
        $language = http_getStringRequest('adminLanguage', '');

        $this->submittedLogin = $login;

        /* Validate inputs */
        if ($login === '' or $password === '') {
            $this->message = $this->get_locale('Error_InvalidCredentials');
            $this->messageType = 'error';
            $this->initialise_Login();
            return;
        }

        /* Load administrator manager */
        $adminManager = $CaMykS->get_module('SystemAdministratorManager');
        if ($adminManager === false) {
            $this->message = $this->get_locale('Error_AuthenticationFailed');
            $this->messageType = 'error';
            $this->initialise_Login();
            return;
        }

        $user = $adminManager->get_libraryInstance('User');
        if ($user === false) {
            $this->message = $this->get_locale('Error_AuthenticationFailed');
            $this->messageType = 'error';
            $this->initialise_Login();
            return;
        }

        /* Search active user by Login or Email */
        if (!$user->load_fromLoginOrEmail($login)) {
            $this->message = $this->get_locale('Error_InvalidCredentials');
            $this->messageType = 'error';
            $this->initialise_Login();
            return;
        }

        /* Check account status (2 = enabled) */
        if ((int)$user->Status === 0) {
            $this->message = $this->get_locale('Error_AccountDisabled');
            $this->messageType = 'error';
            $this->initialise_Login();
            return;
        } elseif ((int)$user->Status === 1) {
            $this->message = $this->get_locale('Error_AccountNotConfirmed');
            $this->messageType = 'error';
            $this->initialise_Login();
            return;
        } elseif ((int)$user->Status !== 2) {
            $this->message = $this->get_locale('Error_AccountDisabled');
            $this->messageType = 'error';
            $this->initialise_Login();
            return;
        }

        /* Check password */
        if (!$user->check_password($password)) {
            $this->message = $this->get_locale('Error_InvalidCredentials');
            $this->messageType = 'error';
            $this->initialise_Login();
            return;
        }

        /* Check if 2FA is required for this user */
        if ($user->{'2FAPlugin'} !== '' and $user->{'2FAKey'} !== '') {
            /* Store pending user ID in session */
            $CaMykS->set_sessionValue('Admin_Pending2FA_UserId', $user->id);
            $CaMykS->set_sessionValue('Admin_Pending2FA_Language', $language);

            /* Redirect to 2FA prompt */
            $CaMykS->HTMLPage->set_redirect($this->get_actionLink('Display2FA'));
            $CaMykS->close();
            return;
        }

        /* Log user in */
        $this->log_userIn($user, $language);
    }

    /**
     * Initialise 2FA code entry form.
     * @return void
     */
    protected function initialise_Display2FA(): void {
        global $CaMykS;

        $userId = (int)$CaMykS->get_sessionValue('Admin_Pending2FA_UserId', 0);
        if ($userId === 0) {
            /* No pending 2FA login, redirect to login */
            $CaMykS->HTMLPage->set_redirect($this->get_actionLink('Login'));
            $CaMykS->close();
            return;
        }

        /* Build 2FA form */
        $this->loginForm = new HTMLForm(array(
            'Name'   => 'Admin2FAForm',
            'Action' => $this->get_actionLink('Check2FA'),
            'Method' => 'POST',
        ));

        /* Update layout */
        $this->update_selectedLayout('Confirm2FA');
    }

    /**
     * Execute 2FA verification.
     * @return void
     */
    protected function execute_Check2FA(): void {
        global $CaMykS;

        $userId = (int)$CaMykS->get_sessionValue('Admin_Pending2FA_UserId', 0);
        $language = (string)$CaMykS->get_sessionValue('Admin_Pending2FA_Language', '');
        $code = http_getStringRequest('admin2FACode', '');

        if ($userId === 0) {
            $CaMykS->HTMLPage->set_redirect($this->get_actionLink('Login'));
            $CaMykS->close();
            return;
        }

        /* Load user */
        $adminManager = $CaMykS->get_module('SystemAdministratorManager', true);
        $user = $adminManager ? $adminManager->get_libraryInstance('User', $userId) : false;
        if ($user === false or !$user->load() or (int)$user->Status !== 2) {
            $this->message = $this->get_locale('Error_AuthenticationFailed');
            $this->messageType = 'error';
            $this->initialise_Login();
            return;
        }

        /* Verify 2FA code with component */
        $authComponent = $CaMykS->get_component($user->{'2FAPlugin'}, true);
        if ($authComponent === false) {
            $this->message = $this->get_locale('Error_AuthenticationFailed');
            $this->messageType = 'error';
            $this->initialise_Login();
            return;
        }

        $valid = $authComponent->confirm_userLogin(array('User' => $user, 'Code' => $code));
        if (!$valid) {
            $this->message = $this->get_locale('Error_2FAFailed');
            $this->messageType = 'error';
            $this->initialise_Display2FA();
            return;
        }

        /* Clear 2FA pending session */
        $CaMykS->delete_sessionValue('Admin_Pending2FA_UserId');
        $CaMykS->delete_sessionValue('Admin_Pending2FA_Language');

        /* Update last 2FA check date */
        $user->Last2FACheckDate = time();

        /* Log user in */
        $this->log_userIn($user, $language);
    }

    /**
     * Execute user logout.
     * @return void
     */
    protected function execute_Logout(): void {
        global $CaMykS;

        /* Clear admin session values */
        $CaMykS->delete_sessionValue('Admin_User');
        $CaMykS->delete_sessionValue('Admin_Pending2FA_UserId');
        $CaMykS->delete_sessionValue('Admin_Pending2FA_Language');

        /* Set logout notification */
        $CaMykS->set_sessionValue('AdminLogin_Message', array(
            'Content' => $this->get_locale('Message_LoggedOut'),
            'Type'    => 'message',
        ));

        /* Redirect to clean admin URL */
        $CaMykS->HTMLPage->set_redirect($this->get_actionLink('Login'));
        $CaMykS->close();
    }

    /**
     * Execute external OAuth / SSO login redirect.
     * @return void
     */
    protected function execute_OAuthLogin(): void {
        global $CaMykS;

        $provider = http_getStringRequest('provider', '');
        $authComponent = $CaMykS->get_component($provider, true);

        if ($authComponent === false or !($authComponent instanceof \CaMykS2\AuthSSOComponent)) {
            $this->message = $this->get_locale('Error_AuthenticationFailed');
            $this->messageType = 'error';
            $this->initialise_Login();
            return;
        }

        /* Initialise SSO login flow */
        $callbackURL = $this->get_actionLink('OAuthCallback', array('provider' => $provider));
        $success = $authComponent->initialise_userLogin(array('CallbackURL' => $callbackURL));

        if (!$success) {
            $this->message = $this->get_locale('Error_AuthenticationFailed');
            $this->messageType = 'error';
            $this->initialise_Login();
            return;
        }

        $CaMykS->close();
    }

    /**
     * Execute external OAuth / SSO callback verification.
     * @return void
     */
    protected function execute_OAuthCallback(): void {
        global $CaMykS;

        $provider = http_getStringRequest('provider', '');
        $authComponent = $CaMykS->get_component($provider, true);

        if ($authComponent === false or !($authComponent instanceof \CaMykS2\AuthSSOComponent)) {
            $this->message = $this->get_locale('Error_AuthenticationFailed');
            $this->messageType = 'error';
            $this->initialise_Login();
            return;
        }

        $loginResult = $authComponent->confirm_userLogin($_REQUEST);
        if ($loginResult === false) {
            $this->message = $this->get_locale('Error_AuthenticationFailed');
            $this->messageType = 'error';
            $this->initialise_Login();
            return;
        }

        /* Retrieve external user information */
        $userInfo = $authComponent->get_userInfo();
        $email = $userInfo['email'] ?? $loginResult;

        /* Find matching admin user */
        $adminManager = $CaMykS->get_module('SystemAdministratorManager', true);
        $user = $adminManager ? $adminManager->get_libraryInstance('User') : false;

        if ($user === false or !$user->load_fromField('Email', $email) or (int)$user->Status !== 2) {
            $this->message = $this->get_locale('Error_AuthenticationFailed');
            $this->messageType = 'error';
            $this->initialise_Login();
            return;
        }

        /* Log user in */
        $this->log_userIn($user);
    }

    /* Mark: Internal helper methods */

    /**
     * Finalise user login, store session and redirect to admin home.
     * @param object $user
     * @param string $language
     * @return void
     */
    protected function log_userIn(object $user, string $language=''): void {
        global $CaMykS;

        /* Update last connection date */
        $user->LastConnectionDate = time();
        $user->save();

        /* Store user info in session */
        $sessionUser = array(
            'id'        => (int)$user->id,
            'Login'     => $user->Login,
            'Email'     => $user->Email,
            'FirstName' => $user->FirstName,
            'LastName'  => $user->LastName,
            'Type'      => $user->Type,
            'Language'  => $language !== '' ? $language : ($CaMykS->get_configValue('Admin_DefaultLanguage') ?: $CaMykS->get_currentLanguageValue()),
        );
        $CaMykS->set_sessionValue('Admin_User', $sessionUser);

        /* Redirect to clean admin URL */
        $adminEntryPoint = $CaMykS->get_configValue('Admin_EntryPoint', 'admin.php');
        $cleanAdminUrl = dirname(client_getCurrentURL()).'/'.$adminEntryPoint;
        $CaMykS->HTMLPage->set_redirect($cleanAdminUrl);
        $CaMykS->close();
    }

    /**
     * Load external OAuth / SSO auth providers.
     * @return void
     */
    protected function load_externalAuthProviders(): void {
        global $CaMykS;

        $this->externalAuthProviders = array();

        /* Discover enabled AuthOAuth / AuthSSO components */
        $ssoComponents = $CaMykS->get_enabledComponents('AuthSSO');
        foreach ($ssoComponents as $name => $component) {
            $this->externalAuthProviders[] = array(
                'Name'  => $name,
                'Title' => $component->get_title(),
                'Link'  => $this->get_actionLink('OAuthLogin', array('provider' => $name)),
            );
        }
    }

    /* Mark: Public getters for layout */

    /**
     * Check if a status or error message is present.
     * @return bool
     */
    public function has_message(): bool {
        return $this->message !== '';
    }

    /**
     * Return message string.
     * @return string
     */
    public function get_message(): string {
        return $this->message;
    }

    /**
     * Return message type.
     * @return string
     */
    public function get_messageType(): string {
        return $this->messageType;
    }

    /**
     * Return previously submitted login.
     * @return string
     */
    public function get_submittedLogin(): string {
        return $this->submittedLogin;
    }

    /**
     * Check if multiple languages are available.
     * @return bool
     */
    public function has_multipleLanguages(): bool {
        return count($this->availableLanguages) > 1;
    }

    /**
     * Return available languages array.
     * @return array
     */
    public function get_availableLanguages(): array {
        return $this->availableLanguages;
    }

    /**
     * Return selected language.
     * @return string
     */
    public function get_selectedLanguage(): string {
        return $this->selectedLanguage;
    }

    /**
     * Check if external auth providers are configured.
     * @return bool
     */
    public function has_externalAuthProviders(): bool {
        return count($this->externalAuthProviders) > 0;
    }

    /**
     * Return external auth providers list.
     * @return array
     */
    public function get_externalAuthProviders(): array {
        return $this->externalAuthProviders;
    }

    /**
     * Return action link for admin login.
     * @param string $action
     * @param array $params
     * @return string
     */
    public function get_actionLink(string $action='', array $params=array()): string {
        $link = client_getCurrentURL();

        if ($action !== '') {
            $link .= '?AdminAction='.$action;
            foreach ($params as $name => $value)
                $link .= '&'.$name.'='.$value;
        }

        return $link;
    }
}
?>
